*This project has been created as part of the 42 curriculum by kkoc, hingenc.*

<p align="center">
  <img src="assets/logo.svg" alt="push_swap logo" width="260">
</p>

<p align="center"><i>Sort a stack of integers with two stacks and the fewest moves possible.</i></p>

<p align="center">
  <img src="https://img.shields.io/badge/language-C-00599C?style=flat-square&logo=c&logoColor=white" alt="C">
  <img src="https://img.shields.io/badge/school-42%20Istanbul-000000?style=flat-square&logo=42&logoColor=white" alt="42 Istanbul">
  <img src="https://img.shields.io/badge/valgrind-no%20leaks-2ea44f?style=flat-square" alt="Valgrind">
</p>

<p align="center">
  <a href="#description">Description</a> ·
  <a href="#instructions">Instructions</a> ·
  <a href="#operations">Operations</a> ·
  <a href="#algorithms">Algorithms</a> ·
  <a href="#benchmarks">Benchmarks</a> ·
  <a href="#project-structure">Structure</a> ·
  <a href="#resources">Resources</a>
</p>

---

## Description

`push_swap` sorts a list of integers using two stacks, **`a`** and **`b`**, and
a fixed set of eleven operations. The program prints the operations it uses on
the standard output, one per line.

The point of the project is to make algorithmic complexity concrete: an
algorithm is judged by **how many push_swap operations it prints**, not by how
fast it runs on the CPU.

The program ships four strategies:

| Flag | Strategy | Complexity (in operations) |
|------|----------|----------------------------|
| `--simple` | Minimum extraction | O(n²) |
| `--medium` | Chunk sort, chunks of about √n values | O(n√n) |
| `--complex` | LSD radix sort on ranks | O(n log n) |
| `--adaptive` *(default)* | Picks one of the three from the input's disorder | depends on the input |

## Instructions

### Quick start

```bash
git clone https://github.com/Kaan-Kocc/push_swap-42.git
cd push_swap-42
make
./push_swap 2 1 3 6 5 8
```

### Make targets

| Command | Effect |
|---------|--------|
| `make` | Builds `./push_swap` |
| `make clean` | Removes the object files |
| `make fclean` | Removes the object files and the binary |
| `make re` | `fclean` then `all` |

The Makefile compiles with `cc -Wall -Wextra -Werror` and does not relink when
nothing has changed.

### Usage

```
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <integers...>
```

- Integers can be separate arguments or one quoted string: `./push_swap "3 2 1"`.
- The **first** number is the **top** of stack `a`.
- With no arguments the program prints nothing.

```bash
$ ./push_swap 2 1 3 6 5 8
ra
pb
rra
pb
pb
sa
pa
pa
pa

$ ./push_swap --complex 4 67 3 87 23 | wc -l    # count the moves
$ ARG="4 67 3 87 23"; ./push_swap --simple $ARG
```

### Errors

Any of the following prints `Error` and a newline on the standard error, and
exits with status 1:

- an argument that is not an integer
- a value outside the `int` range
- a duplicate value
- an empty argument

### Benchmark mode

`--bench` prints a report on the **standard error** after sorting, so the move
list on the standard output stays clean:

```bash
$ ./push_swap --bench --adaptive 4 67 3 87 23 2> bench.txt
$ cat bench.txt
[bench] disorder: 40.00%
[bench] strategy: Adaptive / O(n*sqrt(n))
[bench] total_ops: 17
[bench] sa: 0 sb: 0 ss: 0 pa: 5 pb: 5
[bench] ra: 2 rb: 3 rr: 0 rra: 0 rrb: 2 rrr: 0
```

## Operations

| Move | What it does |
|------|--------------|
| `sa` / `sb` | Swap the top two elements of `a` / `b` |
| `ss` | `sa` and `sb` at the same time |
| `pa` | Take the top of `b` and put it on top of `a` |
| `pb` | Take the top of `a` and put it on top of `b` |
| `ra` / `rb` | Rotate `a` / `b` up: the top element goes to the bottom |
| `rr` | `ra` and `rb` at the same time |
| `rra` / `rrb` | Reverse rotate `a` / `b`: the bottom element goes to the top |
| `rrr` | `rra` and `rrb` at the same time |

## Algorithms

### Preparation: ranks

After parsing, each value is replaced by its **rank**, its position in sorted
order from `0` to `n - 1`. Sorting the ranks sorts the original values, and the
strategies can work with small consecutive numbers. This step only rewrites the
input and prints no operation.

```
input:  42  -7  100  3
ranks:   2   0    3  1
```

### Disorder metric

Disorder is measured once, on the initial stack:

```
disorder = (number of pairs i < j with a[i] > a[j]) / (n * (n - 1) / 2)
```

It is `0` for a sorted stack and `1` for a reversed one.

### Simple: minimum extraction, O(n²)

Until three elements are left in `a`: find the minimum, bring it to the top
with the shorter rotation (`ra` or `rra`), and `pb` it. Sort the last three
with a hard-coded case table, then `pa` everything back.

> **Cost.** Each extraction costs at most n/2 rotations and one push, so the
> extraction phase is at most about n²/2 moves, plus n `pa` at the end.
> Total O(n²), with O(1) extra space beyond the two stacks.

### Medium: chunks, O(n√n)

Let `c = ceil(sqrt(n))`. Chunk *k* holds the ranks from `(k-1)c` to `kc - 1`.

1. Scan `a` from the top. If the top value is in the current chunk, `pb` it,
   and if it is in the lower half of the chunk also `rb` it to send it towards
   the bottom of `b`. Otherwise `ra`. When a chunk is complete, move to the
   next one.
2. While `b` is not empty, bring its maximum to the top with the shorter
   rotation (`rb` or `rrb`) and `pa` it.

> **Cost.** Phase 1 scans `a` once per chunk: about √n chunks × at most n
> rotations = O(n√n). In phase 2 the upper halves of recent chunks are near the
> top of `b` and the lower halves near the bottom, so the maximum is always
> within O(√n) of one end. n extractions × O(√n) = O(n√n).

### Complex: LSD radix sort, O(n log n)

Go through the bits of the ranks from the least significant. For each bit, look
at the top of `a`: if the bit is `0`, `pb`, otherwise `ra`. After n steps, `pa`
everything back. The order is stable, so after the last bit the stack is sorted.

> **Cost.** `ceil(log2(n))` passes, each with n moves (`pb` or `ra`) plus at
> most n `pa`: at most `2 · n · ceil(log2(n))` = O(n log n).

### Adaptive

Each disorder range from the subject is mapped to the strategy of the matching
complexity class:

| Disorder | Strategy | Class |
|----------|----------|-------|
| below 0.2 | simple | O(n²) |
| 0.2 to below 0.5 | medium | O(n√n) |
| 0.5 and above | complex | O(n log n) |

- **Low disorder (< 0.2).** The stack is almost sorted, so little work is
  needed. The simple strategy always takes the shorter rotation, so elements
  already near the top cost very few moves.
- **Medium disorder (0.2 to 0.5).** The chunk strategy stays around O(n√n). It
  beats the simple strategy on large inputs and does not need the fixed number
  of passes of the radix sort.
- **High disorder (≥ 0.5).** The input is far from sorted, so we use the
  strategy with the best guaranteed bound: at most `2 · n · ceil(log2(n))`
  moves whatever the input.

Random permutations have an average disorder of 0.5. We measured roughly 0.41
to 0.60 for 100 numbers and 0.47 to 0.53 for 500 numbers, so on random input
the adaptive mode switches between medium and complex depending on which side
of 0.5 the input falls. That is why the adaptive averages below sit between the
two.

Computing the disorder (O(n²) comparisons) and the ranks is CPU work on the
input and is not counted in the operation model.

## Benchmarks

Random permutations, default (adaptive) mode:

| n | Runs | Average moves | Worst |
|---|------|---------------|-------|
| 100 | 60 | 899 | 1084 |
| 500 | 40 | 7116 | 7539 |

Each strategy on random permutations:

| n | Simple (avg) | Medium (avg) | Complex |
|---|--------------|--------------|---------|
| 100 | 1463 | 785 | 1084 |
| 500 | 32574 | 7417 | 6784 |

Every run was checked by replaying the printed moves on the input, and memory
was checked with valgrind (no leaks).

## Project structure

```
push_swap-42/
├── Makefile
├── push_swap.h
├── main.c               entry point
├── arg.c, pars.c        argument parsing and error handling
├── normalize.c          replaces values with their ranks
├── order.c              is_sorted, disorder, adaptive selection
├── strategy.c           runs the selected strategy
├── simple.c             minimum extraction
├── medium.c             chunk sort
├── complex.c            radix sort
├── bench.c              --bench report
├── push_swap_utils.c    helper functions
├── ft_split.c
├── moves/               the eleven operations
└── assets/logo.svg
```

## Contributions
 
- kkoc: worked together with hingenc on every part of the project: the design
  of the strategies, the implementation (parsing and error handling, the
  eleven operations, the simple, medium, complex and adaptive strategies, the
  benchmark mode), the testing and this documentation.
- hingenc: worked together with kkoc on every part of the project: the design
  of the strategies, the implementation (parsing and error handling, the
  eleven operations, the simple, medium, complex and adaptive strategies, the
  benchmark mode), the testing and this documentation.

## Resources

- Big-O notation, selection sort and radix sort articles (Wikipedia).
- The push_swap subject (version 1.2).
### Use of AI

We used an AI assistant (Claude, by Anthropic). It helped us with:
 
- **Resources and algorithms:** the list of general references above, the
  written explanation of the algorithms and of their complexity, and the idea
  of replacing the values by their ranks once (`normalize.c`), which the
  strategies rely on.
- **The benchmark mode:** writing `bench.c` and adapting its output to the
  format of the subject.
- **Build and fixes:** the `Makefile`, the prototypes in `push_swap.h`,
  `strategy.c`, and fixing the compile errors and bugs found during the review
  (the order of function definitions in the parser, undefined behavior in
  `ft_memmove`, the size of the stacks for quoted arguments, Norm violations).
- **Testing:** throw-away scripts that replay the printed operations, random
  tests, and valgrind and AddressSanitizer runs (these scripts are not part of
  the repository), and a draft of this README.
