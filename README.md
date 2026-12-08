*This project has been created as part of the 42 curriculum by felixrod, imelkonj.*

# Push_swap

**Adaptive stack sorting in C | 42 Barcelona — Rank 01**

## Description

Push_swap is a constrained sorting problem: given a sequence of unique signed integers, generate a short sequence of instructions that sorts them in ascending order using only two stacks and eleven permitted operations.

This implementation follows subject version 1.2 and explores three sorting algorithms with different operation-count complexity targets, plus an adaptive dispatcher that selects a strategy according to the initial disorder of the input. The project was developed by two learners at 42 Barcelona using a mob programming approach, with shared ownership of the entire codebase.

The objective is not merely to sort correctly, but to understand the trade-offs between operation count, computational overhead, memory usage and implementation complexity. The solver does not claim to produce a mathematically minimal sequence for every permutation.

## Quick summary

| Strategy | Idea | Bound (emitted operations) | Mean ops, 100 / 500 random integers |
| --- | --- | --- | ---: |
| Simple | Greedy insertion: always perform the cheapest move | O(n²) | 560 / 5,090 |
| Medium | Rank chunks of width 3·⌈√n⌉, then maximum-first reconstruction | O(n√n) | 647 / 5,865 |
| Complex | Binary MSD radix partitioning of ranks | O(n log n) | 758 / 5,273 |
| Adaptive (default) | Disorder D < 0.2 → Simple, D < 0.5 → Medium, otherwise Complex | depends on D | 696 / 5,528 |

Every strategy delegates inputs of five or fewer elements to `small_sort`. Details and measurement method: [Measured performance](#measured-performance).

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
  - [Use of AI](#use-of-ai)

## Instructions

### Compilation

```sh
make          # builds push_swap (and libft) with -Wall -Wextra -Werror
make bonus    # builds the checker
make clean    # removes object files
make fclean   # removes object files and executables
make re       # rebuilds from scratch
```

No installation is required: the executables are created at the repository root. A second `make` neither recompiles nor relinks.

### Execution

```sh
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <integers...>
```

The flags precede the integer arguments. Only one strategy selector is permitted; adaptive mode is the default. The benchmark flag may precede or follow the strategy selector.

```sh
./push_swap 4 -2 9 0 1
./push_swap --simple 5 4 3 2 1
./push_swap --medium "8 2 5 -1 3"
./push_swap --complex --bench 9 3 7 1 5
./push_swap --bench --adaptive 4 67 3 87 23
```

Input accepts separate integers or quoted groups, with optional signs and values within the signed `int` range. Duplicate values, malformed tokens, overflow, unknown flags and conflicting strategy selectors are rejected with `Error\n` on standard error. No arguments produce no output; already sorted inputs require no operations.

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

<details>
<summary>Source tree (folders and files)</summary>

```text
.
├── Makefile
├── checker_linux             # Supplied reference checker, if present
├── includes/
│   └── push_swap.h
├── libft/                    # Bundled C utility library, including get_next_line
└── srcs/
    ├── main.c
    ├── checker/
    │   └── checker.c         # Custom bonus checker
    ├── error/
    │   └── error.c           # "Error" on stderr and exit
    ├── parsing/              # Flags and integer validation
    │   ├── parse_options.c
    │   ├── parse_numbers.c
    │   └── parse_int.c
    ├── stack/                # Circular doubly linked list
    │   ├── stack_create.c    # Node creation and insertion
    │   ├── stack_remove.c    # Removal and cleanup
    │   ├── stack_query.c     # Size, position, membership
    │   ├── stack_order.c     # Minimum, maximum, sorted check
    │   └── stack_metrics.c   # Ranking and disorder
    ├── operations/           # Eleven stack instructions
    │   ├── swap_movements.c
    │   ├── push_movements.c
    │   ├── rotate_movements.c
    │   ├── reverse_rotate_movements.c
    │   └── move_to_top.c     # Shortest rotation to bring a node to the top
    ├── strategies/
    │   ├── execute_strategy.c    # Dispatcher
    │   ├── adaptive/adaptive.c   # Disorder-based selection
    │   ├── small_sort/small_sort.c
    │   ├── simple/           # simple.c, simple_cost.c (greedy rotation cost)
    │   ├── medium/           # medium.c, medium_chunks.c (chunk ranges)
    │   └── complex/          # complex.c, complex_partition.c (MSD partitions)
    └── bench/                # bench.c, bench_operations.c (--bench report)
```

</details>

Prototypes in `includes/push_swap.h` are grouped in the same order as these folders.

The stacks use doubly linked circular lists. Each node stores its original value, its rank and pointers to its next and previous neighbors. Rotations can therefore update the head pointer in constant time; pushes transfer existing nodes rather than allocating new ones. The program uses explicit context structures rather than global variables.

The `push_swap` execution pipeline:

<details>
<summary>Flow chart: execution pipeline</summary>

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

</details>

The bonus `checker` is a separate executable described in [Bonus: checker](#bonus-checker).

## Sorting strategies

The complexity classes below concern **emitted Push_swap operations**, as required by the subject. They must not be confused with the CPU time spent searching linked lists or computing ranks.

| Strategy | Algorithm | Operation-count target | Auxiliary space |
| --- | --- | --- | --- |
| Simple | Greedy insertion (cheapest move first) | O(n²) | O(1) |
| Medium | Rank-based chunks | O(n√n) (argued below) | O(1) |
| Complex | Recursive MSD radix partitioning | O(n log n) | O(log n) |
| Adaptive | Disorder-based dispatch | Depends on regime | O(log n) worst case |

All strategies share O(n) storage for the input nodes; auxiliary space excludes that storage and streamed output.

### Simple — greedy insertion

Inputs of five or fewer elements are delegated to `small_sort`. Otherwise the algorithm (`srcs/strategies/simple/simple.c`) works in four steps:

1. **Seed:** push the first two elements of A to B with `pb pb`.
2. **A → B:** while A holds more than three elements, compute for every element of A its target in B (the largest value smaller than it, or the maximum of B if none) and the cost of rotating both stacks so that the element and its target reach the top. The cheapest candidate is moved and pushed with `pb`. B therefore stays in circular descending order.
3. **Sort three:** `sort_three` orders the three elements left in A with at most two instructions.
4. **B → A:** while B is not empty, compute for every element of B its target in A (the smallest value larger than it, or the minimum of A if none), move the cheapest candidate and push it with `pa`. A stays in circular ascending order. Finally, `move_to_top` rotates the minimum of A to the top.

The cost of a candidate (`srcs/strategies/simple/simple_cost.c`) compares four direction combinations: forward/forward, reverse/reverse, forward/reverse and reverse/forward, where the reverse distance of position p in a stack of size m is p − m. When both rotations go in the same direction they are merged into `rr` or `rrr`, so the cost is max(|rA|, |rB|); otherwise it is |rA| + |rB|. The search stops early when a candidate costs zero.

There are O(n) transfers and each one needs at most O(n) rotations, which gives O(n²) emitted instructions. In practice the greedy choice and the merged rotations keep the constant small on both random and nearly sorted inputs in our measurements. The price is CPU time: each of the O(n) steps evaluates O(n) candidates, and each evaluation searches O(n) nodes for the target and positions, so the search costs O(n³) CPU time in the worst case without emitting any instruction.

<details>
<summary>Flow chart: Simple</summary>

```mermaid
flowchart TD
    A1[Start with A populated and B empty] --> A0{At most 5 elements?}
    A0 -->|Yes| A9[small_sort]
    A0 -->|No| A2[pb, pb]
    A2 --> A3{More than 3 elements in A?}
    A3 -->|Yes| A4[For each element of A: target in B and rotation cost]
    A4 --> A5[Rotate both stacks for the cheapest candidate, using rr or rrr when possible]
    A5 --> A6[pb]
    A6 --> A3
    A3 -->|No| A7[sort_three]
    A7 --> A8{Is B empty?}
    A8 -->|No| B1[For each element of B: target in A and rotation cost]
    B1 --> B2[Rotate both stacks for the cheapest candidate]
    B2 --> B3[pa]
    B3 --> A8
    A8 -->|Yes| B4[Rotate the minimum of A to the top]
    B4 --> B5[End: A is sorted]
```

</details>

### Medium — rank-based chunk sorting

Values are mapped to consecutive ranks from 0 to n−1. A chunk contains up to `3 * ceil(sqrt(n))` consecutive ranks in the current implementation.

1. Search forward and backward from the top of A to find the nearest node belonging to the active chunk.
2. Rotate it to the top via the shorter direction and push it to B.
3. Rotate B for elements in the lower half of the chunk, improving the layout for reconstruction. Where possible, combine that rotation with a pending A rotation using `rr`.
4. Advance the chunk boundaries when the current range is exhausted.
5. Repeatedly move the maximum remaining element of B to its top and push it back to A.

#### Why Medium meets the O(n√n) target

Let c = 3·⌈√n⌉ be the chunk width (`get_chunk_size`). There are ⌈n/c⌉, that is O(√n), chunks.

- **Reconstruction: at most c + 1 operations per element.** During the push phase, the upper half of each chunk stays on top of B and the lower half is sent to the bottom with `rb` or `rr` (`resolve_pending_rb`). B therefore ends, from top to bottom, as U<sub>k</sub> … U<sub>1</sub> U<sub>0</sub> L<sub>0</sub> L<sub>1</sub> … L<sub>k</sub>: the elements of the highest chunk form one block of at most c nodes that wraps around the top/bottom boundary of B. The maximum of B always belongs to the highest remaining chunk, so `move_to_top` reaches it in at most c rotations by the shorter side, and those rotations only move nodes of that block. When the block is exhausted, the next chunk forms the new boundary block. Each `pa` therefore costs at most c + 1 operations, n·(c + 1) = O(n√n) in total. This bound follows directly from the code.
- **Push phase: about one sweep of A per chunk.** `find_closest` takes the chunk member nearest to the top in either direction, so a chunk is collected while walking around A roughly once: O(n) rotations plus one `pb` and at most one `rb`/`rr` per element. Over O(√n) chunks this gives O(n√n). Because the nearest-first walk can change direction, this part is an argument rather than a strict proof; a worst-case analysis of nearest-first walks only guarantees an extra logarithmic factor.
- **Measured growth.** The ratio between emitted operations and n√n stays bounded as n grows, while the ratio to n log n keeps increasing, which is the behavior of an O(n√n) method:

| n | Mean ops (Medium) | ops / (n√n) | ops / (n log₂ n) |
| ---: | ---: | ---: | ---: |
| 100 | 644 | 0.64 | 0.97 |
| 200 | 1,677 | 0.59 | 1.10 |
| 500 | 5,908 | 0.53 | 1.32 |
| 1,000 | 15,613 | 0.49 | 1.57 |
| 2,000 | 42,025 | 0.47 | 1.92 |

Each row averages 12 random inputs (5 for 1,000 and 2,000).

<details>
<summary>Flow chart: Medium</summary>

```mermaid
flowchart TD
    B1[Assign a rank to each value] --> B2[Set the first chunk boundaries]
    B2 --> B3{Does A contain a value in this chunk?}
    B3 -->|Yes| B4[Find the closest rank in the active chunk]
    B4 --> B5[Rotate A to bring the target to the top]
    B5 --> B6[pb]
    B6 --> B7{Is the rank in the lower half of the chunk?}
    B7 -->|Yes| B8[Rotate B; use rr when beneficial]
    B7 -->|No| B3
    B8 --> B3
    B3 -->|No| B9{Are there more chunks to process?}
    B9 -->|Yes| B10[Advance the chunk boundaries]
    B10 --> B3
    B9 -->|No| B11{Is B empty?}
    B11 -->|No| B12[Find the maximum rank in B]
    B12 --> B13[Rotate B to bring the maximum to the top]
    B13 --> B14[pa]
    B14 --> B11
    B11 -->|Yes| B15[End: A is sorted]
```

</details>

### Complex — most significant digit (MSD) radix sort

Instead of processing every bit across the whole stack from least to most significant, this implementation recursively partitions contiguous rank ranges beginning with their most significant bit.

- In A, ranks with a zero at the current bit are pushed to B; ranks with a one remain in A.
- In B, ranks with a one are pushed to A; ranks with a zero remain in B.
- Each recursive call handles a known-size segment and the next lower bit. Higher ranks are placed before lower ranks are pushed on top of them.
- Rotations are restored when necessary to protect elements outside the active segment.
- Partitioning stops as soon as the required number of elements has been transferred.
- The first call is `msd_sort_a(n, bits(n − 1) − 1)`. For a segment of `size` elements, `zeros = min(2^bit, size)` and `ones = size − zeros`; when `ones` is 0 the bit separates nothing and the call moves on to the next bit without emitting operations.
- Base cases: a segment of two elements in A only needs `sa` if inverted; a segment of at most two elements in B uses `msd_small_b` (`sb` if the smaller one is on top, then `pa` for each).

Because ranks are consecutive and distinct, each recursive segment has a predictable zero/one population. At each bit level, disjoint segments contain at most n elements in total. Partitioning, including restoration, costs O(n) emitted operations per level; there are O(log n) levels, yielding O(n log n) operations and O(log n) recursive auxiliary space.

The preprocessing implementation computes ranks by pairwise comparisons in O(n²) CPU time without emitting stack operations. Disorder measurement and duplicate detection also use pairwise searches. Consequently, the operation bound is not an end-to-end CPU-time bound.

<details>
<summary>Flow chart: Complex</summary>

```mermaid
flowchart TD
    C1["Assign ranks 0 to n minus 1"] --> C2["msd_sort_a(n, bits(n minus 1) minus 1)"]
    subgraph SA["msd_sort_a(size, bit): segment on top of A"]
        A1{"size at most 2?"} -->|Yes| A2["sa if the two are inverted; return"]
        A1 -->|No| A3["zeros = min(2^bit, size), ones = size minus zeros"]
        A3 --> A4{"ones = 0?"}
        A4 -->|Yes| A5["msd_sort_a(size, bit minus 1)"]
        A4 -->|No| A6["partition_a: bit 0 to B with pb, bit 1 rotated with ra"]
        A6 --> A7["rra the rotations if the segment is smaller than A"]
        A7 --> A8["msd_sort_a(ones, bit minus 1)"]
        A8 --> A9["msd_sort_b(zeros, bit minus 1)"]
    end
    subgraph SB["msd_sort_b(size, bit): segment on top of B"]
        B1{"size at most 2?"} -->|Yes| B2["msd_small_b: sb if needed, then pa each; return"]
        B1 -->|No| B3["zeros and ones as in A"]
        B3 --> B4{"ones = 0?"}
        B4 -->|Yes| B5["msd_sort_b(size, bit minus 1)"]
        B4 -->|No| B6["partition_b: bit 1 to A with pa, bit 0 rotated with rb"]
        B6 --> B7["rrb the rotations if the segment is smaller than B"]
        B7 --> B8["msd_sort_a(ones, bit minus 1)"]
        B8 --> B9["msd_sort_b(zeros, bit minus 1)"]
    end
    C2 --> A1
```

</details>

### Adaptive — disorder-based selection

The adaptive strategy measures the initial disorder of stack A before any operations are performed. The implementation traverses the circular doubly linked list and counts each pair of elements exactly once.

`compute_disorder` (`srcs/stack/stack_metrics.c`) visits every pair of positions (i, j) with i above j and counts the pairs whose values are inverted:

```text
D = inverted pairs / (n(n − 1) / 2)
```

D lies between 0 and 1: a sorted input has D = 0 and a reverse-sorted input has D = 1. Empty and single-element stacks return 0 directly to avoid a division by zero. The measurement costs O(n²) CPU time and emits no instruction.

| Initial disorder | Selected method | Operation target |
| --- | --- | --- |
| D = 0 | No sorting | 0 instructions |
| 0 < D < 0.2 | Simple | O(n²) |
| 0.2 ≤ D < 0.5 | Medium | O(n√n) |
| 0.5 ≤ D ≤ 1 | Complex | O(n log n) |

The cutoffs follow the subject's required regimes. Greedy insertion handles low disorder, where few elements are out of place and the cheapest moves are short; chunking provides an intermediate strategy; MSD offers a predictable bit-depth bound for highly disordered inputs. The thresholds are not presented as experimentally optimal. Explicit selectors allow the methods to be compared on identical inputs.

**Why not always Simple?** Simple has the lowest average on our random samples, but that is an empirical result for these sizes: its guaranteed bound is only O(n²) operations, and its candidate search costs O(n³) CPU time. The adaptive mode follows the regimes required by the subject and keeps the O(n log n) guarantee of Complex for highly disordered inputs.

For n ≤ 5 every strategy delegates to `small_sort`. The benchmark label still shows the selected strategy (for example `Adaptive(Simple)`), not the routine that emitted the operations.

<details>
<summary>Flow chart: Adaptive</summary>

```mermaid
flowchart TD
    D1[Parse input and build stack A] --> D2[Compute initial disorder D]
    D2 --> D3{Is D equal to 0?}
    D3 -->|Yes| D4[Emit no operations]
    D3 -->|No| D5{Is D below 0.2?}
    D5 -->|Yes| D6[Run Simple]
    D5 -->|No| D7{Is D below 0.5?}
    D7 -->|Yes| D8[Run Medium]
    D7 -->|No| D9[Run Complex MSD]
    D4 --> D10[End]
    D6 --> D10
    D8 --> D10
    D9 --> D10
```

</details>

## Benchmark and validation

### Built-in benchmark

`--bench` prints the initial disorder as a percentage with two decimals, the strategy and its complexity class, the total number of instructions and the count of each of the eleven instructions. The operation stream remains on stdout, while benchmark metrics are sent to stderr. Example for `./push_swap --bench 4 67 3 87 23 -10 0 42`:

```text
[bench] disorder: 57.14%
[bench] strategy: Adaptive(Complex) / O(n log n)
[bench] total_ops: 21
[bench] sa: 1 sb: 1 ss: 0
[bench] pa: 6 pb: 6
[bench] ra: 5 rb: 2 rr: 0
[bench] rra: 0 rrb: 0 rrr: 0
```

With an explicit selector the label omits the adaptive wrapper, for example `Complex / O(n log n)`.

```sh
./push_swap --complex --bench 4 67 3 87 23 > operations.txt 2> benchmark.txt
./checker_linux 4 67 3 87 23 < operations.txt
cat benchmark.txt
```

### Subject performance thresholds

The limits are strict inequalities, not inclusive.

| Input size | Minimum | Good | Excellent |
| ---: | ---: | ---: | ---: |
| 100 | < 2,000 | < 1,500 | < 700 |
| 500 | < 12,000 | < 8,000 | < 5,500 |

### Measured performance

An internal development validation suite, not included in the submitted repository, was run with seed `42`: 200 random inputs per size (the same inputs for each strategy) and every permutation of sizes 2 through 5. All 2,304 strategy/input combinations passed, including the suite's separate input-validation checks. The manual evaluation checklist below requires no additional script.

Simple was later rewritten as greedy insertion, so its rows come from a separate run of the current code: 200 random inputs per size in the evaluation-sheet ranges plus all 152 permutations of sizes 2 through 5, every output accepted by the checker. The other rows are unchanged from the seed-42 suite.

The campaign covered 576 generated input cases: 400 random inputs, 153 exhaustive permutations, 22 structured and disorder-boundary cases, and one signed-integer-limit case. The results below include **only the random inputs**, so each row summarizes 200 validated runs.

| Size | Strategy | Min | Median | Mean | P95 | Max | Minimum | Good | Excellent |
| ---: | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 100 | Simple | 494 | 561 | 560.4 | 601 | 634 | 100.0% | 100.0% | 100.0% |
| 100 | Medium | 558 | 646 | 646.5 | 707 | 736 | 100.0% | 100.0% | 93.0% |
| 100 | Complex (MSD) | 714 | 757 | 757.9 | 779 | 799 | 100.0% | 100.0% | 0.0% |
| 100 | Adaptive | 558 | 707.5 | 696.1 | 775 | 799 | 100.0% | 100.0% | 49.0% |
| 500 | Simple | 4,800 | 5,098 | 5,089.7 | 5,308 | 5,425 | 100.0% | 100.0% | 100.0% |
| 500 | Medium | 5,451 | 5,849 | 5,865.3 | 6,173 | 6,353 | 100.0% | 100.0% | 1.0% |
| 500 | Complex (MSD) | 5,198 | 5,272 | 5,272.7 | 5,320 | 5,347 | 100.0% | 100.0% | 100.0% |
| 500 | Adaptive | 5,219 | 5,310 | 5,527.7 | 6,032 | 6,353 | 100.0% | 100.0% | 55.5% |

P95 is the nearest-rank 95th percentile. Threshold rates use the strict limits defined by the subject; they measure operation count, not sorting correctness. A forced strategy can sort successfully while exceeding a performance threshold.

**Key findings:**

- **100 integers:** Simple had the lowest mean (560.4); Medium averaged 646.5 operations, with 186 of 200 runs below the excellent threshold.
- **500 integers:** Simple averaged 5,089.7 and Complex MSD 5,272.7 (maximum 5,347); both met the excellent threshold in every run.
- **Adaptive (default):** all 400 random inputs met the good and minimum thresholds. Excellent performance was achieved in 49% of the 100-element runs and 55.5% of the 500-element runs.
- **Simple (greedy insertion):** all 400 random inputs were sorted correctly and met the excellent threshold, with the lowest means of the forced strategies (560.4 for 100 and 5,089.7 for 500). Its O(n²) bound is an upper bound on emitted instructions, not a prediction for these sizes: choosing the cheapest move and merging rotations into `rr`/`rrr` keeps the constant small. The price is CPU time, since every step evaluates every candidate.

### Adaptive strategy selection in the random sample

| Size | Simple selected | Medium selected | Complex selected | Excellent runs |
| ---: | ---: | ---: | ---: | ---: |
| 100 | 0 | 101 | 99 | 98/200 |
| 500 | 0 | 90 | 110 | 111/200 |

Random permutations tend to have disorder near 0.5. As a result, the adaptive strategy often switches between Medium and Complex. This explains why the default mode does not always select the algorithm with the lowest average operation count for a given input size. The explicit strategy flags remain useful for controlled comparisons, while the adaptive dispatcher preserves the subject-defined disorder regimes.

The separate structured and inversion-boundary cases also passed correctness checks, including the transitions immediately below, at and above 0.2 and 0.5. These cases are not included in the random-input statistics. For example, reverse-sorted inputs required 850 operations for 100 elements and 5,766 for 500 in Complex mode. The default mode gives the same counts, because D = 1 selects Complex, so a reverse-sorted input of 100 elements is good but not excellent.

These measurements describe this test campaign, not an asymptotic proof, a guarantee for every permutation, or an official evaluation result. The seed-42 suite did not use the custom bonus checker; the Simple re-run did.

## Manual evaluation checklist

The following tests can be run from the project root. Commands use **Bash** on Linux/WSL and standard command-line utilities. If your interactive shell is Fish, run `bash` first.

<details>
<summary>Show the ten test groups</summary>

### 1. Makefile targets

```bash
make fclean
make
make
make clean
make
make re
make bonus
```

**Expected:** all targets build successfully with `-Wall -Wextra -Werror`. The second consecutive `make` must neither recompile nor relink; `clean` removes object files, and `re` rebuilds from scratch. `make bonus` builds the custom `checker` executable.

If the supplied Linux reference checker is present, make it executable:

```bash
chmod +x checker_linux
```

### 2. Empty, sorted and small inputs

```bash
./push_swap
./push_swap 42
./push_swap -3 -1 0 2 5
./push_swap " -3 -1 +0 2 5 "
```

**Expected:** no output on either stdout or stderr for any of the four commands.

```bash
./push_swap --complex 2 1
./push_swap 2 1 | ./checker_linux 2 1
./push_swap 3 2 1 | ./checker_linux 3 2 1
./push_swap 5 1 4 2 3 | ./checker_linux 5 1 4 2 3
./push_swap "8 -2 0" +3 -5 | ./checker_linux 8 -2 0 3 -5
./push_swap -2147483648 2147483647 0 -1 1 | ./checker_linux -2147483648 2147483647 0 -1 1
```

**Expected:** the first command emits exactly `sa` followed by a newline; each pipeline prints `OK`. The last two tests verify mixed argument formats, signed values and integer limits.

### 3. Force each sorting strategy

Use the same input for every selector to compare correctness and operation counts fairly:

```bash
ARG=(4 67 3 87 23 -10 0 42)

./push_swap --simple --bench "${ARG[@]}" | ./checker_linux "${ARG[@]}"
./push_swap --medium --bench "${ARG[@]}" | ./checker_linux "${ARG[@]}"
./push_swap --complex --bench "${ARG[@]}" | ./checker_linux "${ARG[@]}"
./push_swap --adaptive --bench "${ARG[@]}" | ./checker_linux "${ARG[@]}"
./push_swap --bench "${ARG[@]}" | ./checker_linux "${ARG[@]}"
```

**Expected:** each checker invocation prints `OK`; benchmark metrics report the appropriate strategy. The last two commands must select the same internal method because adaptive mode is the default.

### 4. Disorder and adaptive thresholds

The following inputs have known inversion counts. The five-element permutations contain ten unique pairs, making the 20% and 50% boundaries easy to verify manually.

```bash
./push_swap --bench 1 2 3 4 5 > /dev/null
./push_swap --bench 2 1 3 4 5 > /dev/null
./push_swap --bench 3 1 2 4 5 > /dev/null
./push_swap --bench 3 2 1 5 4 > /dev/null
./push_swap --bench 4 3 1 2 5 > /dev/null
./push_swap --bench 4 3 2 1 5 > /dev/null
./push_swap --bench 5 4 3 2 1 > /dev/null
```

| Input | Expected disorder | Expected strategy label |
| --- | ---: | --- |
| `1 2 3 4 5` | 0.00% | `Adaptive(None) / O(1)` |
| `2 1 3 4 5` | 10.00% | `Adaptive(Simple) / O(n^2)` |
| `3 1 2 4 5` | 20.00% | `Adaptive(Medium) / O(n sqrt(n))` |
| `3 2 1 5 4` | 40.00% | `Adaptive(Medium) / O(n sqrt(n))` |
| `4 3 1 2 5` | 50.00% | `Adaptive(Complex) / O(n log n)` |
| `4 3 2 1 5` | 60.00% | `Adaptive(Complex) / O(n log n)` |
| `5 4 3 2 1` | 100.00% | `Adaptive(Complex) / O(n log n)` |

The sorted case must also report `total_ops: 0`. The redirection hides stdout only; benchmark statistics remain visible on stderr.

### 5. Invalid arguments and error handling

```bash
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

**Expected:** each command prints exactly `Error` followed by a newline on stderr, emits nothing on stdout and exits unsuccessfully.

To verify the output channels explicitly:

```bash
./push_swap 1 1 2>/dev/null | wc -l   # 0
./push_swap 1 1 >/dev/null           # Error on stderr
./push_swap 1 1; echo "$?"          # Error, then a non-zero exit status
```

### 6. Benchmark output and operation counters

```bash
TMP=$(mktemp -d)
ARG=(4 67 3 87 23 -10 0 42)

./push_swap --complex "${ARG[@]}" > "$TMP/plain" 2> "$TMP/plain.err"
./push_swap --complex --bench "${ARG[@]}" > "$TMP/bench.ops" 2> "$TMP/bench.err"

cmp "$TMP/plain" "$TMP/bench.ops"
wc -c < "$TMP/plain.err"
./checker_linux "${ARG[@]}" < "$TMP/bench.ops"
wc -l < "$TMP/bench.ops"
sort "$TMP/bench.ops" | uniq -c
cat "$TMP/bench.err"

rm -r "$TMP"
```

**Expected:** `cmp` prints nothing (the operation streams are identical); the plain stderr file contains zero bytes; the checker prints `OK`. The line count equals `total_ops`, and every instruction frequency matches its benchmark counter (instructions absent from the stream must have a count of zero). The sum of the eleven counters equals `total_ops`.

### 7. Performance — random inputs of 100 and 500 integers

Generate unique integers with GNU `shuf`. Keep each generated input unchanged while comparing strategies.

```bash
mapfile -t ARG < <(shuf -i 0-999999 -n 100)
./push_swap --simple --bench "${ARG[@]}" | ./checker_linux "${ARG[@]}"
./push_swap --medium --bench "${ARG[@]}" | ./checker_linux "${ARG[@]}"
./push_swap --complex --bench "${ARG[@]}" | ./checker_linux "${ARG[@]}"
./push_swap --bench "${ARG[@]}" | ./checker_linux "${ARG[@]}"
```

```bash
mapfile -t ARG < <(shuf -i 0-999999 -n 500)
./push_swap --simple --bench "${ARG[@]}" | ./checker_linux "${ARG[@]}"
./push_swap --medium --bench "${ARG[@]}" | ./checker_linux "${ARG[@]}"
./push_swap --complex --bench "${ARG[@]}" | ./checker_linux "${ARG[@]}"
./push_swap --bench "${ARG[@]}" | ./checker_linux "${ARG[@]}"
```

**Expected:** `OK` in every case. Compare `total_ops` with the [subject performance thresholds](#subject-performance-thresholds). For the default adaptive mode, the minimum targets are fewer than 2,000 operations for 100 integers and fewer than 12,000 for 500 integers. In the development sample Simple had the lowest mean at both sizes, followed by Medium at 100 elements and Complex at 500 elements. Individual results vary.

Repeat with freshly generated inputs to avoid relying on a single favorable permutation. To count emitted instructions independently of benchmark mode:

```bash
./push_swap "${ARG[@]}" | wc -l
```

### 8. Structured inputs and radix boundaries

```bash
mapfile -t ARG < <(seq 0 99)
./push_swap "${ARG[@]}" | wc -l

mapfile -t ARG < <(seq 99 -1 0)
./push_swap --bench "${ARG[@]}" | ./checker_linux "${ARG[@]}"

ARG=(1 0 $(seq 2 99))
./push_swap --bench "${ARG[@]}" | ./checker_linux "${ARG[@]}"

mapfile -t ARG < <(seq 499 -1 0)
./push_swap --complex --bench "${ARG[@]}" | ./checker_linux "${ARG[@]}"
```

**Expected:** zero operations for the sorted input and `OK` for all three other inputs. These tests exercise fully reversed and nearly sorted data; the random-input performance statistics are not guarantees for these structured inputs.

Check sizes immediately around powers of two to exercise incomplete MSD rank segments:

```bash
for N in 7 8 9 15 16 17 31 32 33; do
    mapfile -t ARG < <(shuf -i 0-9999 -n "$N")
    printf 'Size %s: ' "$N"
    ./push_swap --complex "${ARG[@]}" | ./checker_linux "${ARG[@]}"
done
```

**Expected:** `OK` for every size.

### 9. Norm and memory management

If Norminette and Valgrind are installed in the evaluation environment:

```bash
norminette includes srcs libft

valgrind --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all --error-exitcode=99 ./push_swap --complex 4 -2 9 0 1 > /dev/null
valgrind --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all --error-exitcode=99 ./push_swap --medium 4 -2 9 0 1 > /dev/null
valgrind --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all --error-exitcode=99 ./push_swap --simple 4 -2 9 0 1 > /dev/null
valgrind --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all --error-exitcode=99 ./push_swap 1 2 1
```

**Expected:** no Norm violations, no memory leaks and no invalid memory accesses. The final command intentionally exercises cleanup after a parsing error; the program's `Error` message and unsuccessful exit are expected, but Valgrind must report zero memory errors.

### 10. Bonus checker evaluation

Build the custom checker and test its behavior independently of `push_swap`:

```bash
make bonus

# No instructions: already sorted / not sorted
./checker 1 2 3 < /dev/null
./checker 2 1 < /dev/null

# Valid instructions
printf 'sa\n' | ./checker 2 1
printf 'sa\nrra\n' | ./checker 3 2 1
printf 'pb\n' | ./checker 1 2

# Invalid instructions and malformed lines
printf 'sx\n' | ./checker 2 1
printf 'saX\n' | ./checker 2 1
printf 'sa \n' | ./checker 2 1
printf 'sa' | ./checker 2 1

# Invalid arguments and no arguments
./checker 1 1 < /dev/null
./checker 2147483648 < /dev/null
./checker "" 1 < /dev/null
./checker < /dev/null
```

**Expected:** the first command prints `OK`; the second prints `KO`; `sa` on `2 1` prints `OK`; `sa` followed by `rra` on `3 2 1` prints `OK`; `pb` leaves B non-empty and therefore prints `KO`. Each malformed instruction and invalid argument must print `Error` on standard error; `printf 'sa'` is rejected because every instruction must end with a newline. The final no-argument command produces no output.

Exercise all eleven operations and compare the custom checker with the supplied reference checker:

```bash
printf 'pb\npb\nss\nrr\nrrr\nra\nrra\nrb\nrrb\nsb\nsa\npa\npa\n' | ./checker_linux 4 3 2 1
printf 'pb\npb\nss\nrr\nrrr\nra\nrra\nrb\nrrb\nsb\nsa\npa\npa\n' | ./checker 4 3 2 1

mapfile -t ARG < <(shuf -i 0-999999 -n 100)
./push_swap --medium "${ARG[@]}" | ./checker "${ARG[@]}"
./push_swap --complex "${ARG[@]}" | ./checker "${ARG[@]}"
./push_swap "${ARG[@]}" | ./checker "${ARG[@]}"
```

**Expected:** both checkers print `KO` for the eleven-operation sequence and agree with each other; each `push_swap` pipeline prints `OK`. Repeat with 500 integers.

</details>


## Bonus: checker

The project includes a custom `checker` executable, built separately from `push_swap`. It receives the initial integers as command-line arguments and reads the operation sequence from standard input. Each line is checked against the eleven permitted instructions and dispatched to the corresponding stack operation. At EOF, the checker validates the final state: stack A must be sorted in ascending order and stack B must be empty.

```sh
./push_swap --complex 3 2 1 | ./checker 3 2 1
printf 'sa\n' | ./checker 2 1
printf 'pb\n' | ./checker 2 1
```

The first two examples print `OK`; the last prints `KO` because B is not empty. When run interactively, finish entering instructions with Ctrl+D. When instructions arrive through a pipe, EOF is received automatically when the producer closes its output.

| Checker output | Meaning |
| --- | --- |
| `OK` | A is sorted and B is empty. |
| `KO` | A is not sorted or B is not empty. |
| `Error` on stderr | Invalid arguments or an unknown/malformed instruction. |

For valid input, the checker prints only `OK` or `KO`; it does not print the operations being replayed. With no integer arguments, it produces no output.

## Contributions

This project was developed entirely through **mob programming**. Both learners worked together on the same codebase throughout the whole development: we alternated the role of writing code, while the other learner reviewed and proposed changes, and every design or implementation decision was discussed and applied by consensus. The project was not divided into individually owned modules, which is why both rows below are intentionally identical.

| 42 login | Contributions |
| --- | --- |
| `felixrod` | Shared design, implementation, debugging, testing and optimization of the project. |
| `imelkonj` | Shared design, implementation, debugging, testing and optimization of the project. |

Their joint contributions include:

- Input parsing, validation and error handling.
- Circular doubly linked stacks and the eleven permitted operations.
- Design and implementation of the Simple, Medium, Complex and Adaptive strategies.
- Disorder measurement, benchmark instrumentation and performance optimization.
- The bonus checker, including instruction parsing and final-state validation.
- Code review, correctness testing and technical decision-making.

Both learners share responsibility for the entire implementation and its technical decisions. Source-file authorship and Git commit ownership do not necessarily reflect individual contributions, as the code was developed collaboratively. Both learners are expected to be able to explain and defend every part of the project.

## Resources

- Donald E. Knuth — *The Art of Computer Programming*, Volume 3: Sorting and Searching.
- [NIST Dictionary of Algorithms and Data Structures](https://xlinux.nist.gov/dads/) — algorithm terminology and complexity concepts.
- [Princeton Algorithms, 5.1 String Sorts](https://algs4.cs.princeton.edu/51radix/) — radix sorts, MSD and LSD partitioning principles.
- [GNU Make Manual](https://www.gnu.org/software/make/manual/) — build targets and dependencies.
- [42 Norminette](https://github.com/42School/norminette) — coding-style validation.
- Push_swap subject v1.2 — authoritative project requirements and evaluation criteria.

### Use of AI

ChatGPT was used as a learning and review aid to discuss sorting strategies, reason about pointer manipulation and recursive partitions, identify optimization opportunities, interpret benchmark output, and assist with drafting this README and an internal development validation tool (not included in the submitted repository), and the manual evaluation checklist. Algorithm choices and generated material must be understood, tested and reviewed by both learners before submission. This disclosure should be updated if additional AI-assisted tasks are performed during bonus development.
