#!/usr/bin/env python3
"""Reproducible Push_swap correctness and operation-count suite (Python 3)."""
import argparse
import collections
import csv
import itertools
import math
import random
import re
import statistics
import subprocess
import sys
from pathlib import Path

OPS = 'sa sb ss pa pb ra rb rr rra rrb rrr'.split()
MODES = ('simple', 'medium', 'complex', 'adaptive')
LIMITS = {100: (2000, 1500, 700), 500: (12000, 8000, 5500)}


def run(cmd, timeout, data=None):
    return subprocess.run(cmd, input=data, capture_output=True, timeout=timeout)


def disorder(values):
    n = len(values)
    return sum(a > b for i, a in enumerate(values) for b in values[i+1:]) / (n*(n-1)/2) if n > 1 else 0.0


def exact_inversions(n, count):
    """Construct a permutation with exactly count inversions."""
    remaining = list(range(n))
    result = []
    while remaining:
        k = min(count, len(remaining)-1)
        result.append(remaining.pop(k))
        count -= k
    return result


def cases(args):
    rng = random.Random(args.seed)
    for n in range(1, args.exhaustive+1):
        for p in itertools.permutations(range(n)):
            yield 'exhaustive', list(p)
    yield 'integer_limits', [-2147483648, 2147483647, 0, -1, 1]
    for n in (100, 500):
        for _ in range(args.runs):
            yield 'random', rng.sample(range(-1000000, 1000001), n)
        yield 'sorted', list(range(n))
        yield 'reverse', list(range(n-1, -1, -1))
        yield 'rotated', list(range(n//2, n)) + list(range(n//2))
        yield 'nearly_sorted', [1, 0] + list(range(2, n))
        yield 'alternating', [v for i in range(n//2) for v in (n-1-i, i)]
        total = n*(n-1)//2
        for threshold in (0.2, 0.5):
            edge = math.ceil(threshold*total)
            for k in (edge-1, edge, edge+1):
                yield f'boundary_{threshold}_{k}', exact_inversions(n, k)


def check_case(args, mode, values, d):
    tokens = list(map(str, values))
    prefix = [args.solver, '--'+mode]
    result = run(prefix + ['--bench'] + tokens, args.timeout)
    plain = run(prefix + tokens, args.timeout)
    if result.returncode or plain.returncode:
        raise ValueError(f'solver exit: {result.returncode}/{plain.returncode}')
    if plain.stderr or plain.stdout != result.stdout:
        raise ValueError('benchmark changes normal output or plain stderr is not empty')
    lines = result.stdout.splitlines()
    if any(line.decode('ascii') not in OPS for line in lines) or (lines and not result.stdout.endswith(b'\n')):
        raise ValueError('invalid operation stream')
    if d == 0 and lines:
        raise ValueError('sorted input emitted instructions')
    checked = run([args.checker] + tokens, args.timeout, result.stdout)
    if checked.returncode or checked.stdout != b'OK\n' or checked.stderr:
        raise ValueError(f'checker rejected stream: {checked.stdout!r} {checked.stderr!r}')
    stderr = result.stderr.decode('ascii')
    total = re.search(r'^\[bench\] total_ops: (\d+)$', stderr, re.M)
    reported_d = re.search(r'^\[bench\] disorder: (\d+\.\d{2})%$', stderr, re.M)
    strategy = re.search(r'^\[bench\] strategy: (.+)$', stderr, re.M)
    counts = collections.Counter(line.decode('ascii') for line in lines)
    reported = dict(re.findall(r'\b(sa|sb|ss|pa|pb|ra|rb|rr|rra|rrb|rrr): (\d+)', stderr))
    if not total or int(total[1]) != len(lines) or set(reported) != set(OPS):
        raise ValueError('missing or inconsistent benchmark counters')
    if any(int(reported[op]) != counts[op] for op in OPS):
        raise ValueError('per-operation counters do not match stdout')
    if not reported_d or abs(float(reported_d[1])-d*100) > 0.005001:
        raise ValueError('disorder mismatch')
    actual = 'None' if d == 0 else (('Simple' if d < .2 else 'Medium' if d < .5 else 'Complex') if mode == 'adaptive' else mode.title())
    label = f'Adaptive({actual})' if mode == 'adaptive' else mode.title()
    complexity = {'None':'O(1)', 'Simple':'O(n^2)', 'Medium':'O(n sqrt(n))', 'Complex':'O(n log n)'}[actual]
    if not strategy or strategy[1] != f'{label} / {complexity}':
        raise ValueError(f'strategy mismatch: expected {label} / {complexity}, got {strategy[1] if strategy else None}')
    return len(lines), actual


def check_errors(args):
    failures = []
    bad = [('1','1'), ('a',), ('2147483648',), ('-2147483649',), ('+',), ('',), ('  ',), ('1x',), ('--unknown','1'), ('--simple','--medium','1'), ('--bench',), ('1','--simple'), ('1','+1')]
    for tokens in bad:
        try:
            p = run([args.solver, *tokens], args.timeout)
            if p.stdout or p.stderr != b'Error\n':
                failures.append(f'Invalid input not rejected correctly: {tokens!r}')
        except (OSError, subprocess.TimeoutExpired) as e:
            failures.append(f'{tokens!r}: {e}')
    for tokens in ([], ['1'], ['-2','0','3'], ['  -2 +0 3  ']):
        try:
            p = run([args.solver, *tokens], args.timeout)
            if p.returncode or p.stdout or p.stderr:
                failures.append(f'Unexpected output for {tokens!r}')
        except (OSError, subprocess.TimeoutExpired) as e:
            failures.append(f'{tokens!r}: {e}')
    return failures


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--solver', default='./push_swap')
    parser.add_argument('--checker', default='./checker_linux')
    parser.add_argument('--runs', type=int, default=100, help='random inputs per large size')
    parser.add_argument('--seed', type=int, default=42)
    parser.add_argument('--exhaustive', type=int, choices=range(0,8), default=4)
    parser.add_argument('--timeout', type=float, default=10)
    parser.add_argument('--output-dir', type=Path, default=Path('.'))
    args = parser.parse_args()
    if args.runs < 1 or args.timeout <= 0:
        parser.error('runs and timeout must be positive')
    for name in (args.solver, args.checker):
        if not Path(name).is_file():
            parser.error(f'executable not found: {name}')
    args.output_dir.mkdir(parents=True, exist_ok=True)
    failures = check_errors(args)
    rows = []
    grouped = collections.defaultdict(list)
    for case_id, (kind, values) in enumerate(cases(args), 1):
        d = disorder(values)
        for mode in MODES:
            row = dict(case=case_id, kind=kind, size=len(values), disorder=f'{d:.8f}', strategy=mode, executed='', operations='', status='OK', error='')
            try:
                count, actual = check_case(args, mode, values, d)
                row.update(operations=count, executed=actual)
                if kind == 'random':
                    grouped[len(values), mode].append(count)
            except (ValueError, OSError, subprocess.TimeoutExpired) as e:
                row.update(status='FAIL', error=str(e))
                failures.append(f'case {case_id} {kind} {mode}: {e}; input={values!r}')
            rows.append(row)
        if case_id % 25 == 0:
            print(f'Checked {case_id} inputs ({len(rows)} strategy runs)', file=sys.stderr)
    csv_path = args.output_dir / 'benchmark_results.csv'
    with csv_path.open('w', newline='') as f:
        writer = csv.DictWriter(f, fieldnames=list(rows[0]))
        writer.writeheader()
        writer.writerows(rows)
    summary = [f'# Push_swap benchmark\n\nSeed: {args.seed}; random runs per size: {args.runs}; exhaustive maximum size: {args.exhaustive}.', '', f'Validated strategy runs: {len(rows)}; failures (including input checks): {len(failures)}.', '', '| Size | Strategy | Valid / planned | Min | Median | Mean | P95 | Max | Minimum | Good | Excellent |', '|---:|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|']
    for n in LIMITS:
        for mode in MODES:
            a = sorted(grouped[n, mode])
            if not a:
                summary.append(f'| {n} | {mode} | 0/{args.runs} | — | — | — | — | — | — | — | — |')
                continue
            rates = ' | '.join(f'{100*sum(v<t for v in a)/args.runs:.1f}%' for t in LIMITS[n])
            summary.append(f'| {n} | {mode} | {len(a)}/{args.runs} | {a[0]} | {statistics.median(a):g} | {statistics.mean(a):.1f} | {a[math.ceil(.95*len(a))-1]} | {a[-1]} | {rates} |')
    if failures:
        summary += ['', '## Failures', '', '```text', *failures, '```']
    report = '\n'.join(summary)+'\n'
    (args.output_dir/'benchmark_summary.md').write_text(report)
    print(report)
    return int(bool(failures))


if __name__ == '__main__':
    sys.exit(main())
