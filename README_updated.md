*This project has been created as part of the 42 curriculum by felixrod, imelkonj.*

# Push_swap

**Adaptive stack sorting in C | 42 Barcelona — Rank 01**

## Description

Push_swap is a constrained sorting problem: given a sequence of unique signed integers, generate a short sequence of instructions that sorts them in ascending order using two stacks and eleven permitted operations.

This implementation follows subject version 1.2. It provides three distinct sorting algorithms (greedy insertion, rank-based chunk sorting and MSD radix sorting) and an adaptive dispatcher based on the initial disorder of the input. Both learners developed the project collaboratively.

The objective is to minimize emitted operations while respecting the required complexity classes, maintaining correctness and keeping the implementation understandable. The solver does not claim to find a globally minimal instruction sequence for every permutation.

## Contents

- [Instructions](#instructions)
- [The stack model](#the-stack-model)
- [Architecture](#architecture)
- [Sorting strategies](#sorting-strategies)
- [Benchmark and validation](#benchmark-and-validation)
- [Manual evaluation checklist](#manual-evaluation-checklist)
- [Bonus: checker](#bonus-checker)
- [Contributions](#contributions)
- [Resources](#resources)

## Instructions

### Build

A C compiler, GNU Make and a POSIX-compatible environment are required. The bundled Libft is compiled by the Makefile.

```sh
make          # Build push_swap
make bonus    # Build checker
make clean    # Remove object files
make fclean   # Remove objects, binaries and library
make re       # Rebuild from scratch
```

The project uses `cc -Wall -Wextra -Werror`. No external libraries need to be installed.

### Usage

```sh
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <integers...>
```

Flags precede integer arguments. Only one strategy selector is permitted; adaptive mode is the default. The benchmark flag may precede or follow the strategy selector.

```sh
./push_swap 4 -2 9 0 1
./push_swap --simple 5 4 3 2 1
./push_swap --medium "8 2 5 -1 3"
./push_swap --complex --bench 9 3 7 1 5
./push_swap --bench --adaptive 4 67 3 87 23
```

Input accepts separate integers or quoted groups, with optional signs and values within the signed `int` range. Duplicate values, malformed tokens, overflow, unknown flags and conflicting strategy selectors are rejected with `Error\n` on standard error. No arguments produce no output; already sorted inputs require no sorting instructions.

## The stack model

Initially, stack A holds the input in argument order (the first integer is the top), and stack B is empty. Success requires A to be sorted in ascending order from top to bottom and B to be empty.

| Instruction | Effect |
| --- | --- |
| `sa`, `sb` | Swap the top two elements of A or B. |
| `ss` | Swap both stacks. |
| `pa`, `pb` | Move the top element from B to A or A to B. |
| `ra`, `rb` | Move the top element to the bottom of A or B. |
| `rr` | Rotate both stacks. |
| `rra`, `rrb` | Move the bottom element to the top of A or B. |
| `rrr` | Reverse-rotate both stacks. |

Combined instructions count as one emitted operation. Operations that cannot be applied leave the corresponding stack unchanged.

## Architecture

```text
.
├── Makefile
├── includes/
│   └── push_swap.h
├── libft/
└── srcs/
    ├── main.c
    ├── bench/                # Benchmark reporting
    ├── checker/              # Custom bonus checker
    ├── debug/                # Development helpers
    ├── operations/           # Eleven stack instructions
    ├── parsing/              # Flags and integer validation
    ├── stack/                # Node creation, insertion and removal
    ├── strategies/           # Sorting and adaptive dispatch
    └── utils/                # Ranking, disorder and algorithm helpers
```

Both stacks are circular doubly linked lists. Each `t_stack` node stores its original value, rank (`index`), previous and next pointers. Rotations update the head pointer in constant CPU time. Pushes transfer existing nodes without allocating new ones. `t_options` stores configuration and `t_bench` stores counters; `t_greedy` stores signed rotation counts and cost, and `t_msd` groups the recursive radix context. There are no global variables in the sorting design.

```mermaid
flowchart TD
    A[Parse flags and validate integers] --> B[Build stack A]
    B --> C[Measure initial disorder]
    C --> D{Already sorted?}
    D -->|Yes| G[Emit no operations]
    D -->|No| E[Select requested or adaptive strategy]
    E --> F[Emit stack operations to stdout]
    F --> H[Free stacks]
    G --> H
    H --> I[Optional benchmark to stderr]
```

The custom checker is a separate executable. It reuses parsing and stack operations, reads instructions with `get_next_line`, and validates the final state at EOF. Passing a null benchmark pointer to an operation suppresses its instruction output during replay.

## Sorting strategies

### Complexity model

Section VI.3.1 of the subject measures complexity in **emitted Push_swap operations**, not in internal CPU work. Each combined instruction (`ss`, `rr`, `rrr`) counts once. Traversing nodes, comparing values, assigning ranks and estimating rotations do not emit operations.

| Strategy | Algorithm | Operation upper bound | Auxiliary space |
| --- | --- | --- | --- |
| Simple | Greedy insertion sort | O(n²) | O(1) |
| Medium | Rank-based chunk sorting | O(n√n) | O(1) |
| Complex | Recursive MSD radix sorting | O(n log n) | O(log n) |
| Adaptive | Disorder-based dispatch | Regime-dependent | O(log n) worst case |

All strategies share O(n) storage for input nodes; auxiliary space excludes that storage and streamed instructions. These are upper bounds, not claims of tight lower bounds or rankings for finite inputs. Rank assignment and disorder calculation use O(n²) CPU work. Duplicate detection also performs repeated linear searches. Greedy candidate evaluation can require more internal CPU work than the other algorithms.

All strategies delegate inputs of at most five elements to `small_sort()`. Two elements need at most one swap; three need at most one rotation and one swap. For four or five, the smallest elements are moved to B until three remain, the three are sorted, and the saved minima are returned. This bounded-size special case does not change any asymptotic bound.

### Simple — greedy insertion sort

**Why this algorithm?** Greedy insertion is a distinct adaptation of insertion sort that uses the circular stack representation to minimize the immediate cost of each insertion. It is a useful quadratic-upper-bound strategy because it can choose from many candidates rather than always extracting the minimum. Its practical strength is a low operation count, even when the input is large; it does not guarantee a globally optimal sequence.

Implementation: `srcs/strategies/simple.c`, `srcs/utils/simple_utils.c`.

1. Push two elements from A to B to establish a circular descending order in B.
2. While A contains more than three elements, examine every candidate in A. In B, identify the largest value smaller than that candidate, or the maximum if no smaller value exists. This is the insertion target.
3. Evaluate the four combinations of rotation directions for A and B. Select the candidate with the lowest total rotation cost (a zero-cost candidate can be returned immediately). Rotate both stacks, using `rr` or `rrr` for shared rotations, then execute `pb`.
4. Sort the three remaining elements of A.
5. While B is nonempty, examine its candidates. In A, identify the smallest value greater than the candidate, or the minimum if no greater value exists. Choose the cheapest candidate and execute its rotations followed by `pa`.
6. Rotate A until its minimum is at the top.

#### Rotation cost

For signed rotation counts `r_a` and `r_b` (positive for forward, negative for reverse):

- Same direction: `max(abs(r_a), abs(r_b))`, because shared rotations can be combined.
- Opposite directions: `abs(r_a) + abs(r_b)`.

`get_best_rotation()` evaluates both forward and reverse possibilities for each stack and keeps the cheapest combination. The candidate search adds no emitted operations; each selected insertion adds one push.

#### Correctness and invariants

B maintains a circular descending order while A is being emptied. Inserting a value immediately before its descending successor preserves this order, including the wrap from minimum to maximum. Once the remaining three elements of A are sorted, A maintains circular ascending order during reinsertion. Inserting immediately before the ascending successor preserves that invariant. The final rotation moves the minimum to the top, turning circular ascending order into ordinary ascending order. Every transferred element is returned to A.

#### Operation complexity

Let the current stack sizes be `a` and `b`, with `a + b = n`. For any candidate and its destination target, independent shortest rotations require at most `floor(a/2) + floor(b/2) <= n/2` emitted rotations. Evaluating all four direction combinations cannot produce a higher minimum cost than this independent choice. Combined rotations can only reduce it.

There are exactly `n - 3` pushes in each direction for a nontrivial unsorted input of more than five elements. Each insertion therefore costs O(n) operations, and there are O(n) insertions. Sorting three elements costs O(1); final alignment costs O(n). Thus the total is O(n²) operations. The constant number of local variables and fixed-size rotation records gives O(1) auxiliary space.

```mermaid
flowchart TD
    S1[Push two elements to B] --> S2{A size greater than three?}
    S2 -->|Yes| S3[Find cheapest insertion into descending circular B]
    S3 --> S4[Execute rotations and pb]
    S4 --> S2
    S2 -->|No| S5[Sort three elements in A]
    S5 --> S6{B empty?}
    S6 -->|No| S7[Find cheapest insertion into ascending circular A]
    S7 --> S8[Execute rotations and pa]
    S8 --> S6
    S6 -->|Yes| S9[Rotate minimum to top of A]
```

### Medium — rank-based chunk sorting

**Why this algorithm?** Chunk sorting divides the rank range into groups of width proportional to the square root of the input size. It balances the cost of locating eligible elements in A against the cost of retrieving elements from B. It is algorithmically distinct from greedy insertion: it does not maintain a fully ordered circular destination stack or evaluate insertion costs for every candidate.

Implementation: `srcs/strategies/medium.c`, `srcs/utils/medium_utils.c`.

1. Assign consecutive ranks from 0 to `n - 1` using `assign_index()`.
2. Set the chunk width `k = 3 * ceil(sqrt(n))`. The factor three was selected empirically during development; the square-root dependence is what controls asymptotic growth.
3. Use `find_closest()` to locate the nearest eligible rank in either direction of A. In a tie, forward search wins. Rotate it to the top and execute `pb`.
4. If the pushed rank is in the lower half of the active range, rotate B to move it to the bottom. `resolve_pending_rb()` combines this with a forward rotation of A (`rr`) when the next eligible candidate requires one.
5. When no eligible rank remains in A, advance both range boundaries. Repeat until A is empty.
6. Repeatedly locate the largest remaining value in B, rotate it to the top by the shorter route and execute `pa`.

#### Correctness and invariants

- Ranks are distinct and immutable; they preserve the order of the original values.
- Chunks are processed in increasing rank order and a completed chunk has no elements left in A.
- During distribution, the current chunk is added at the two ends of B: upper-half ranks at the top, lower-half ranks at the bottom. Older chunks retain their relative order and are nested inside newer chunks. Individual halves are not internally sorted.
- In circular order, the two halves of the newest chunk form one contiguous block across the top/bottom boundary. Removing nodes from that block preserves its circular contiguity.
- During reconstruction the maximum remaining element is always pushed to the top of A. A therefore remains ascending and B eventually becomes empty.

For example, three complete chunks can yield the following block layout (each range may be internally unordered):

```text
TOP B
25–29  newest upper half
15–19
 5–9
 0–4
10–14
20–24  newest lower half
BOTTOM B
```

#### Operation complexity: distribution

Let `k` be the chunk width and `c = ceil(n/k)` the number of chunks. For one active chunk, consider the circular order of its eligible nodes at the start of processing. The noneligible nodes between consecutive eligible nodes form gaps whose total length is at most the initial size of A. Searching for the first eligible node costs at most O(n) rotations.

After removing that first node, the removed eligible nodes form a contiguous interval in the original cyclic order of eligible nodes: the next nearest eligible node must be one of the two neighboring unremoved eligible nodes. The head is immediately after the most recently removed node. From that boundary, the outward route toward the next eligible node on that side crosses only its adjacent unprocessed gap (plus at most one step). The shortest eligible route costs no more than that outward route, even when the algorithm instead crosses the explored interval and switches sides.

Charge each extraction to this outward gap plus one. If extraction continues on the same side, the gap is consumed. If it switches sides, that gap can remain pending, but it cannot be charged again on the same side without first removing the eligible node beyond it when the algorithm returns to that side. Thus each gap is charged at most a constant number of times, and the total rotation cost for processing the chunk is O(n). A pending `rr` advances A toward a nearest forward candidate by one step; it cannot increase this shortest extraction cost and is counted once. Each element adds one `pb` and at most one B-placement rotation. Across all chunks, distribution costs O(nc + n) = O(n²/k + n).

#### Operation complexity: reconstruction

After distribution, the newest chunk is a contiguous circular block of at most `k` nodes, with the head at its boundary. All other nodes have smaller ranks. While extracting this chunk, the head remains either within the remaining block or immediately adjacent to it after a removal. Hence a remaining target in the block can be reached through the block from one of its ends in at most O(k) rotations; the shorter route used by `move_to_top()` cannot cost more. The last removal places the head at the boundary of the older region, whose newest remaining chunk again occupies its two ends. This establishes the same invariant for each successive chunk. The final, possibly incomplete chunk also has at most `k` nodes.

There are `n` maximum extractions, each costing O(k) rotations plus one `pa`. Reconstruction therefore costs O(nk + n). Finding the maximum by scanning B is internal CPU work, not an emitted instruction.

Combining both phases:

```text
T(n, k) = O(n²/k + nk + n)
k = 3 * ceil(sqrt(n)) = Θ(sqrt(n))
T(n) = O(n sqrt(n))
```

The algorithm uses a constant number of pointers and counters, giving O(1) auxiliary space. This argument relies on the nearest-eligible selection and the nested chunk layout of this implementation; merely dividing values into chunks would not establish the bound. The charging argument and boundary invariant are the proposed worst-case justification and should be reviewed by both learners for the defense; the implementation is not independently formally verified. Benchmark results are empirical evidence, not the proof.

```mermaid
flowchart TD
    M1[Assign ranks and set chunk boundaries] --> M2{A empty?}
    M2 -->|No| M3{Eligible node in active chunk?}
    M3 -->|No| M4[Advance chunk boundaries]
    M4 --> M2
    M3 -->|Yes| M5[Find closest node and move it to top]
    M5 --> M6[pb]
    M6 --> M7{Lower half of chunk?}
    M7 -->|Yes| M8[rb or rr]
    M7 -->|No| M2
    M8 --> M2
    M2 -->|Yes| M9{B empty?}
    M9 -->|No| M10[Move maximum of B to top and pa]
    M10 --> M9
    M9 -->|Yes| M11[End: A sorted]
```

### Complex — most significant digit (MSD) radix sort

**Why this algorithm?** Binary MSD partitioning exploits consecutive ranks to obtain a logarithmic recursion depth and linear operation work per bit level. Unlike whole-stack LSD passes, it processes known-size segments independently, stops when the required partition population has been transferred, and handles small segments directly. It provides a predictable upper bound for highly disordered inputs without relying on candidate-selection heuristics.

Implementation: `srcs/strategies/complex.c`, `srcs/utils/complex_utils.c`.

1. Assign consecutive ranks from 0 to `n - 1` and calculate the most significant relevant bit.
2. `msd_sort_a()` partitions the active segment in A: push zero-bit ranks to B and rotate one-bit ranks in A.
3. `msd_sort_b()` partitions the active segment in B: push one-bit ranks to A and rotate zero-bit ranks in B.
4. Stop partitioning when the known number of target elements has been moved. Restore the rotations if the active segment does not occupy the entire source stack.
5. Process the higher-rank partition in A before the lower-rank partition in B, decreasing the bit at each recursive level. The lower ranks are then placed above the higher ranks.
6. Segments of at most two elements use direct base cases. A segment with no one-bit ranks skips partitioning and recurses on the next lower bit.

#### Correctness and invariants

Each active segment is a contiguous rank interval whose starting rank is aligned to the current binary partition. This follows from the initial interval `[0, n - 1]` and the recursive split at each bit. Therefore the zero population is `min(size, 1 << bit)` and the one population is the remainder. The active segment is at the top of its source stack; restoring local rotations protects elements outside the segment and returns retained elements to the active prefix. Higher ranks are sorted first, then lower ranks are placed above them. In B, the two-element base case arranges the higher rank first so that successive pushes to A produce ascending order. By induction on bit depth, each call leaves its active ranks sorted in A and preserves the surrounding segments.

#### Operation complexity

Let `m` be an active segment size. Because the required push count is known, each partition examines at most `m` segment elements before stopping. It emits at most `m` pushes/forward rotations and at most `m` restoration rotations. Its cost is therefore O(m). At each recursion level, segments are disjoint and their sizes sum to at most `n`; total work per level is O(n). Consecutive ranks need `ceil(log2(n))` bits for `n > 1`. The recursion has O(log n) levels, and direct base cases add O(n) total operations. Thus the algorithm emits O(n log n) operations. Each recursion frame holds constant state, so auxiliary space is O(log n).

The O(n²) CPU work of assigning ranks is not an emitted-operation cost.

```mermaid
flowchart TD
    C1[Assign ranks and find highest bit] --> C2[Sort active segment]
    C2 --> C3{Size at most two?}
    C3 -->|Yes| C4[Direct base case]
    C3 -->|No| C5{Any one-bit ranks?}
    C5 -->|No| C6[Recurse at next lower bit]
    C5 -->|Yes| C7{Source stack?}
    C7 -->|A| C8[Push zero ranks to B]
    C7 -->|B| C9[Push one ranks to A]
    C8 --> C10[Restore rotations if required]
    C9 --> C10
    C10 --> C11[Sort higher ranks in A]
    C11 --> C12[Sort lower ranks from B into A]
```

### Adaptive — disorder-based selection

**Why this algorithm?** The adaptive dispatcher chooses a distinct strategy according to the initial inversion ratio, satisfying the disorder regimes required by the subject. It does not choose whichever strategy happens to have the lowest empirical count for a given input size; the thresholds are specified by the subject.

Implementation: `srcs/strategies/adaptive.c`, `srcs/strategies/execute_strategy.c`, `srcs/utils/push_swap_utils.c`.

The disorder `D` is the number of inverted pairs divided by the total number of distinct position pairs. A pair is inverted when its first value is larger than its second value. For `n >= 2`, the denominator is `n(n - 1)/2`. Empty and one-element inputs return zero. Sorted inputs have `D = 0`; reverse-sorted inputs have `D = 1`.

| Initial disorder | Selected method | Operation upper bound |
| --- | --- | --- |
| D = 0 | No sorting | 0 instructions |
| 0 < D < 0.2 | Greedy insertion | O(n²) |
| 0.2 ≤ D < 0.5 | Chunk sorting | O(n√n) |
| 0.5 ≤ D ≤ 1 | MSD radix sorting | O(n log n) |

The dispatcher measures disorder before any stack operations and emits no operations itself. Its complexity in the Push_swap model is the upper bound of the selected strategy. Disorder measurement takes O(n²) CPU time and O(1) auxiliary space. Including the selected strategy, the worst-case auxiliary space is O(log n). Explicit strategy flags allow controlled comparisons on identical inputs regardless of disorder; the already-sorted fast path applies to all flags.

```mermaid
flowchart TD
    D1[Measure disorder] --> D2{D equals zero?}
    D2 -->|Yes| D3[No operations]
    D2 -->|No| D4{D below 0.2?}
    D4 -->|Yes| D5[Simple]
    D4 -->|No| D6{D below 0.5?}
    D6 -->|Yes| D7[Medium]
    D6 -->|No| D8[Complex MSD]
```

## Benchmark and validation

### Built-in benchmark

`--bench` prints initial disorder (two decimal places), requested/executed strategy information, operation complexity, total instructions and counts for all eleven instructions. Operations remain on stdout; benchmark information is written to stderr. Combined operations count once.

```sh
./push_swap --complex --bench 4 67 3 87 23 > operations.txt 2> benchmark.txt
./checker 4 67 3 87 23 < operations.txt
cat benchmark.txt
```

### Subject performance thresholds

The limits are strict inequalities.

| Input size | Minimum | Good | Excellent |
| ---: | ---: | ---: | ---: |
| 100 | < 2,000 | < 1,500 | < 700 |
| 500 | < 12,000 | < 8,000 | < 5,500 |

### Current validation campaign — 7 December 2026

For each input size, 100 independent random permutations of unique integers from 0 to 9999 were generated with `shuf`. Each input was shared across all four strategy selectors. Instructions were counted directly from stdout, independently of `--bench`, and replayed through the custom bonus checker. The two campaigns comprise 800 strategy/input runs, all returning `OK`.

| Size | Strategy | Runs | Min | Mean | Max | Correct | Excellent |
| ---: | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 100 | Simple | 100 | 495 | 560.72 | 632 | 100/100 | 100/100 |
| 100 | Medium | 100 | 575 | 648.22 | 736 | 100/100 | 96/100 |
| 100 | Complex MSD | 100 | 725 | 759.01 | 785 | 100/100 | 0/100 |
| 100 | Adaptive | 100 | 580 | 708.56 | 785 | 100/100 | 43/100 |
| 500 | Simple | 100 | 4,775 | 5,078.24 | 5,344 | 100/100 | 100/100 |
| 500 | Medium | 100 | 5,462 | 5,872.50 | 6,283 | 100/100 | 2/100 |
| 500 | Complex MSD | 100 | 5,197 | 5,276.81 | 5,344 | 100/100 | 100/100 |
| 500 | Adaptive | 100 | 5,197 | 5,510.51 | 6,283 | 100/100 | 59/100 |

Every run also met the minimum and good operation thresholds. Simple had the lowest mean at both sizes; Medium performed well at 100 elements but rarely met the excellent threshold at 500. Complex consistently met the excellent threshold at 500, but not at 100. Adaptive preserves the required disorder-based selection rather than choosing the empirically cheapest algorithm for each input size. These finite-size results do not contradict the asymptotic upper bounds.

The random inputs were not saved or seeded for this campaign. Median and percentile values were not recorded. These measurements supersede the earlier minimum-extraction Simple results; they are not a guarantee for every permutation or an official evaluation result.

### Exhaustive small-input validation

| Strategy | Three elements | Five elements |
| --- | ---: | ---: |
| Simple | 6/6 | 120/120 |
| Medium | 6/6 | 120/120 |
| Complex | 6/6 | 120/120 |
| Adaptive | 6/6 | 120/120 |
| Total | 24/24 | 480/480 |

All 504 small-input runs returned `OK` using the custom checker. Together with the random campaigns, this gives 1,304 successful sorting runs in the reported suites. Single-element inputs emitted zero operations for all four selectors.

### Additional pre-evaluation checks

- Norminette passed after the checker cleanup changes.
- Clean mandatory and bonus builds succeeded; repeated make invocations showed no recompilation. `fclean` removed both executables.
- Invalid integers, duplicates, overflow, unknown/repeated/conflicting strategy flags and a strategy without integers were rejected in the tested cases. No arguments returned status 0 silently.
- Adaptive selection was verified at 0%, 10%, 20%, 30%, 50% and 60% disorder, with the expected strategy and correct output in the tested cases.
- Benchmark separation was verified: Complex emitted 749 instructions with and without `--bench`, and plain stderr was empty. Simple's 544 emitted instructions matched all reported counters, including combined rotations.
- Valgrind reported zero remaining heap bytes for the tested 500-element mandatory strategies and adaptive run. The pasted adaptive log was truncated before its final error summary. Tested parser error paths and the four checker scenarios below reported zero remaining bytes and zero memory errors.

| Checker scenario | Result | Allocations / frees | Remaining bytes |
| --- | --- | ---: | ---: |
| Invalid final instruction | Error | 12 / 12 | 0 |
| Invalid instruction with buffered trailing lines | Error | 13 / 13 | 0 |
| Valid sorted result | OK | 10 / 10 | 0 |
| Valid unsorted result | KO | 10 / 10 | 0 |

These are local development checks. Independent reference-checker validation and the live coding exercise remain appropriate preparation for the evaluation.

## Manual evaluation checklist

Commands below use Fish on Linux/WSL unless otherwise noted. Build both programs first. The official `checker_linux` is supplied by 42 separately and should also be used for final validation, since the custom checker shares the solver's operation implementation.

### 1. Compilation and relinking

```fish
make fclean
make
make
make clean
make
make re
make bonus
```

Verify compilation without warnings, expected outputs, and no recompilation or relinking on the second consecutive `make`. Verify the bonus binary is created.

### 2. Empty, sorted and small inputs

```fish
./push_swap
./push_swap 42
./push_swap 2 3
./push_swap 0 1 2 3
./push_swap 0 1 2 3 4 5 6 7 8 9
./push_swap 2 1 0 | ./checker 2 1 0
./push_swap 1 5 2 4 3 | ./checker 1 5 2 4 3
./push_swap "8 -2 0" +3 -5 | ./checker 8 -2 0 3 -5
./push_swap -2147483648 2147483647 0 -1 1 | ./checker -2147483648 2147483647 0 -1 1
```

The first five commands must emit no instructions. The pipelines must report `OK`. Check multiple small permutations; the evaluation considers at most five operations acceptable for three elements and at most fifteen for five elements (three and twelve respectively are good).

### 3. Strategy flags and adaptive default

```fish
set ARG 4 67 3 87 23 -10 0 42
for strategy in simple medium complex adaptive
    ./push_swap --$strategy --bench $ARG | ./checker $ARG
end
./push_swap --bench $ARG | ./checker $ARG
```

All must report `OK`. Default mode and explicit adaptive mode must select the same strategy.

### 4. Disorder boundaries

```fish
./push_swap --bench 1 2 3 4 5 >/dev/null
./push_swap --bench 2 1 3 4 5 >/dev/null
./push_swap --bench 3 1 2 4 5 >/dev/null
./push_swap --bench 3 2 1 5 4 >/dev/null
./push_swap --bench 4 3 1 2 5 >/dev/null
./push_swap --bench 4 3 2 1 5 >/dev/null
./push_swap --bench 5 4 3 2 1 >/dev/null
```

Expected disorder: 0%, 10%, 20%, 40%, 50%, 60%, 100%. Expected strategies: None, Simple, Medium, Medium, Complex, Complex, Complex. The sorted case must emit zero operations. Small inputs may use the common small-sort implementation after dispatch.

### 5. Error handling

```fish
./push_swap 1 2 1
./push_swap 1 +1
./push_swap 1 hello 2
./push_swap 2147483648
./push_swap -2147483649
./push_swap 1x
./push_swap +
./push_swap ""
./push_swap "   "
./push_swap --unknown 1
./push_swap --simple --medium 1
./push_swap --bench
./push_swap 1 --simple
```

Each invalid invocation must print `Error` followed by a newline to stderr, emit no stdout instructions and exit unsuccessfully.

### 6. Benchmark and operation counters

```fish
set TMP (mktemp -d)
set ARG 4 67 3 87 23 -10 0 42
./push_swap --complex $ARG >$TMP/plain 2>$TMP/plain.err
./push_swap --complex --bench $ARG >$TMP/bench.ops 2>$TMP/bench.err
cmp $TMP/plain $TMP/bench.ops
wc -c <$TMP/plain.err
./checker $ARG <$TMP/bench.ops
wc -l <$TMP/bench.ops
sort $TMP/bench.ops | uniq -c
cat $TMP/bench.err
rm -r $TMP
```

The operation streams must match; plain stderr must contain zero bytes; the checker must report `OK`. Compare actual instruction frequencies and line count with benchmark counters.

### 7. Performance on identical inputs

```fish
for N in 50 100 500
    set ARG (shuf -i 0-9999 -n $N)
    for strategy in simple medium complex adaptive
        ./push_swap --$strategy --bench $ARG | ./checker $ARG
    end
end
```

Repeat with multiple inputs, saving each input if comparing future revisions. A seed-based test generator or saved corpus makes a campaign reproducible. Report min, median, mean, P95, max, correctness and threshold rates separately for each strategy. Verify with the official checker as well. The evaluation's 50-element comparison is distinct from the 100- and 500-element performance tests.

### 8. Structured inputs and boundaries

```fish
set ARG (seq 0 99)
./push_swap $ARG | wc -l
set ARG (seq 99 -1 0)
./push_swap --bench $ARG | ./checker $ARG
set ARG 1 0 (seq 2 99)
./push_swap --bench $ARG | ./checker $ARG
set ARG (seq 499 -1 0)
./push_swap --complex --bench $ARG | ./checker $ARG
for N in 7 8 9 15 16 17 31 32 33
    set ARG (shuf -i 0-9999 -n $N)
    ./push_swap --complex $ARG | ./checker $ARG
end
```

Also test forced Medium and Simple with sorted, reversed, nearly sorted and alternating high/low ranks. Check incomplete final chunks and inputs near chunk-width changes. Random-case performance is not a universal bound.

### 9. Norm and memory management

```fish
norminette includes srcs libft
valgrind --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all --error-exitcode=99 ./push_swap --complex 4 -2 9 0 1 >/dev/null
valgrind --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all --error-exitcode=99 ./push_swap --medium 4 -2 9 0 1 >/dev/null
valgrind --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all --error-exitcode=99 ./push_swap --simple 4 -2 9 0 1 >/dev/null
valgrind --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all --error-exitcode=99 ./push_swap 1 2 1
printf 'invalid\n' | valgrind --leak-check=full --show-leak-kinds=all ./checker 2 1
printf 'sa\npb\nxx\npa\nra\n' | valgrind --leak-check=full --show-leak-kinds=all ./checker 3 2 1
```

The project must have no Norm errors or memory leaks. The invalid-input tests intentionally print `Error`; verify cleanup on these paths. The checker now releases the current line, both stacks and the buffered get_next_line state before exiting on an invalid instruction. In particular, test invalid instructions followed by additional buffered lines; the expected result is Error with zero bytes remaining and zero memory errors.

### 10. Bonus checker tests

```fish
make bonus
./checker 1 2 3 </dev/null
./checker 2 1 </dev/null
printf 'sa\n' | ./checker 2 1
printf 'sa\nrra\n' | ./checker 3 2 1
printf 'pb\n' | ./checker 1 2
printf 'sx\n' | ./checker 2 1
printf 'saX\n' | ./checker 2 1
printf 'sa \n' | ./checker 2 1
printf 'sa' | ./checker 2 1
./checker 1 1 </dev/null
./checker 2147483648 </dev/null
./checker "" 1 </dev/null
./checker </dev/null
```

Expected outputs for the first five: `OK`, `KO`, `OK`, `OK`, `KO`. Malformed instructions and invalid integers must produce `Error` on stderr. No arguments produce no output. Compare the behavior with the official checker, including combined operations and incomplete sorts.

### 11. Live coding preparation

The evaluation sheet includes a ten-minute live modification to introduce `--count-only`. This is a defense exercise, not a feature claimed to be implemented. Both learners should understand option parsing, operation emission, counter updates and final reporting so they can perform the modification independently.

## Bonus: checker

The custom `checker` receives initial integers and reads one instruction per line from STDIN. It recognizes the eleven permitted operations, applies them without echoing them, and checks at EOF that A is ascending and B is empty.

```sh
./push_swap --complex 3 2 1 | ./checker 3 2 1
printf 'sa\n' | ./checker 2 1
printf 'pb\n' | ./checker 1 2
```

The first two commands return `OK`; the last returns `KO`. For interactive input, Ctrl+D ends the instruction stream.

| Output | Meaning |
| --- | --- |
| `OK` | A sorted ascending and B empty. |
| `KO` | A not sorted or B not empty. |
| `Error` on stderr | Invalid arguments or invalid instruction. |

On an invalid instruction, `execute_line()` returns failure to the checker instead of exiting directly. The checker frees the current line and both stacks, calls `get_next_line(-1)` to release its static stash and reset it to NULL, then invokes the shared `handle_error()`. This explicit cleanup avoids waiting for EOF and leaves the mandatory solver's error handler unchanged. The local Valgrind test with `sa`, `pb`, `xx`, `pa`, `ra` confirmed zero remaining bytes after this change.

The bonus remains subject to the mandatory part being accepted and to evaluation of the remaining error paths.

## Contributions

This project was developed collaboratively through mob programming. Both learners worked on the same codebase, discussing technical decisions, designing algorithms, implementing features, debugging and reviewing results rather than dividing the project into individually owned modules.

| 42 login | Contributions |
| --- | --- |
| `felixrod` | Shared design, implementation, debugging, testing and optimization. |
| `imelkonj` | Shared design, implementation, debugging, testing and optimization. |

Joint contributions include parsing and validation; circular doubly linked stacks and all eleven operations; greedy insertion, chunk and MSD strategies; adaptive dispatch and disorder measurement; benchmark instrumentation; custom checker; code review and testing. Both learners share responsibility for the entire implementation and must be able to explain and defend it. Source-file authorship and commit ownership do not necessarily reflect individual contributions.

## Resources

- Push_swap subject v1.2, particularly VI.3.1, VI.3.3, VI.6 and VII — authoritative requirements.
- 42 Push_swap evaluation sheet — mandatory, performance, live coding and bonus checks.
- Donald E. Knuth, *The Art of Computer Programming*, Volume 3: Sorting and Searching.
- [NIST Dictionary of Algorithms and Data Structures](https://xlinux.nist.gov/dads/) — algorithm terminology and complexity concepts.
- [Princeton Algorithms — radix sorting](https://algs4.cs.princeton.edu/51radix/) — MSD/LSD partitioning principles.
- [GNU Make Manual](https://www.gnu.org/software/make/manual/) — build targets and dependencies.
- [42 Norminette](https://github.com/42School/norminette) — coding-style validation.

### Use of AI

ChatGPT was used as a learning and review aid to discuss sorting strategies, reason about pointer manipulation and recursive partitions, identify possible optimizations, interpret benchmark results, design local validation commands, diagnose checker cleanup and buffered-input memory retention, review the complexity arguments, and assist with README documentation and an earlier internal validation tool (not included in the repository). AI-assisted work is reviewed by both learners, who are responsible for understanding, testing and defending the implementation. The operation-bound arguments in this README are intended for joint review before submission; they are not a substitute for testing or peer evaluation.
