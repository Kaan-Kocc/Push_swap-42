*This project has been created as part of the 42 curriculum by kkoc, hingenc.*

# push_swap

## Description

`push_swap` sorts a stack of integers using two stacks (`a` and `b`) and a
fixed set of eleven operations (`sa sb ss pa pb ra rb rr rra rrb rrr`). The
program prints the list of operations on the standard output, one per line.

The goal of the project is to understand algorithmic complexity in a concrete
way: the cost of an algorithm is measured in the **number of push_swap
operations generated**, not in CPU time.

The program embeds four strategies:

| Flag | Strategy | Complexity (in operations) |
|------|----------|----------------------------|
| `--simple` | Selection by minimum extraction | O(n^2) |
| `--medium` | Chunk-based sort (chunks of about sqrt(n) values) | O(n sqrt(n)) |
| `--complex` | LSD radix sort on ranks | O(n log n) |
| `--adaptive` (default) | Chooses one of the three above from the disorder | depends on the regime |

## Instructions

### Compilation

```
make        # builds ./push_swap
make clean  # removes object files
make fclean # removes object files and the binary
make re     # fclean + all
```

The Makefile compiles with `cc -Wall -Wextra -Werror` and does not relink when
nothing has changed.

### Usage

```
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <integers...>
```

The integers can be given as separate arguments or as one quoted string
(`./push_swap "3 2 1"`). The first number is the top of stack `a`. Without any
argument the program prints nothing.

```
$ ./push_swap 2 1 3 6 5 8
$ ./push_swap --complex 4 67 3 87 23 | wc -l
$ ARG="4 67 3 87 23"; ./push_swap --simple $ARG
```

Errors (non-integer argument, value outside the `int` range, duplicate value,
empty argument) print `Error` followed by a newline on the standard error and
exit with status 1.

### Benchmark mode

`--bench` prints a report on the **standard error** after sorting, so the
operation stream on the standard output is not affected:

```
$ ./push_swap --bench --adaptive 4 67 3 87 23 2> bench.txt
$ cat bench.txt
[bench] disorder: 40.00%
[bench] strategy: Adaptive / O(n*sqrt(n))
[bench] total_ops: 17
[bench] sa: 0 sb: 0 ss: 0 pa: 5 pb: 5
[bench] ra: 2 rb: 3 rr: 0 rra: 0 rrb: 2 rrr: 0
```

## Algorithms

### Preparation: ranks

After parsing, every value is replaced by its rank (its position in the sorted
order, from 0 to n-1). Sorting the ranks sorts the original values, and the
algorithms can then work with small consecutive numbers. This step only
rewrites the input and does not generate any operation.

### Disorder metric

Disorder is measured before any move, on the initial stack:

```
disorder = (number of pairs i < j with a[i] > a[j]) / (n * (n - 1) / 2)
```

It is 0 for a sorted stack and 1 for a reversed one.

### Simple strategy: minimum extraction, O(n^2)

Repeat until 3 elements remain in `a`: find the minimum, bring it to the top
with the shortest rotation (`ra` or `rra`), and push it to `b`. Sort the last
three elements with a hard-coded case table, then push everything back with
`pa`.

*Complexity.* Each extraction costs at most n/2 rotations plus one push, so
the extraction phase costs at most about n^2/2 operations and the final
`pa` phase costs n. Total: O(n^2). Extra space: O(1) beyond the two stacks.

### Medium strategy: chunks, O(n sqrt(n))

Let c = ceil(sqrt(n)). Chunk k holds the ranks from (k-1)c to kc - 1.

1. Scan `a` from the top. If the top value belongs to the current chunk,
   `pb` it. If it is in the lower half of the current chunk, also `rb`, which
   sends it towards the bottom of `b`. Otherwise `ra`. When a chunk is
   complete, move on to the next one.
2. While `b` is not empty, bring its maximum to the top with the shortest
   rotation (`rb` or `rrb`) and `pa` it.

*Complexity.* Phase 1 scans `a` once per chunk. There are about sqrt(n)
chunks and each scan costs at most n rotations, so phase 1 is O(n sqrt(n)).
In phase 2, the upper halves of the recent chunks are on top of `b` and the
lower halves of the recent chunks are at the bottom, so the current maximum
is always within O(sqrt(n)) of one end of `b`. Each of the n extractions then
costs O(sqrt(n)), which is O(n sqrt(n)) in total. Measured operation counts
grow accordingly (see Benchmarks).

### Complex strategy: LSD radix sort, O(n log n)

Process the bits of the ranks from the least significant bit. For each bit:
look at the top of `a`; if the bit is 0, `pb`, otherwise `ra`. After n steps,
`pa` every element of `b` back. The order is stable, so after the last bit
the stack is sorted.

*Complexity.* The number of passes is ceil(log2(n)). Each pass costs n
operations (`pb` or `ra`) plus at most n `pa`, so the total is at most
2 n ceil(log2(n)) = O(n log n). Extra space: O(1) beyond the two stacks.

### Adaptive strategy

The subject fixes the complexity target of each disorder regime, and each
regime is mapped to the strategy of the matching class:

| Disorder | Strategy used | Class |
|----------|---------------|-------|
| below 0.2 | simple | O(n^2) |
| from 0.2 to below 0.5 | medium | O(n sqrt(n)) |
| 0.5 and above | complex | O(n log n) |

The thresholds 0.2 and 0.5 come from the subject, and we kept them. The
reasoning behind the mapping is the following:

- **Low disorder (below 0.2):** the stack is already close to sorted, so only
  a small amount of work is needed. The simple strategy is allowed to cost
  O(n^2), which is the class the subject asks for in this regime. It extracts
  the minimum with the shortest rotation, so an element that is already near
  the top costs very few moves.
- **Medium disorder (0.2 to below 0.5):** the chunk strategy keeps the cost
  around O(n sqrt(n)), which is the class the subject asks for here. It is
  cheaper than the simple strategy on large inputs and does not need the
  fixed number of passes of the radix sort.
- **High disorder (0.5 and above):** the input is far from sorted, so we use
  the strategy with the best guaranteed upper bound. The radix sort always
  costs at most 2 n ceil(log2(n)) operations, whatever the order of the input.

What we observed: random permutations have an average disorder of 0.5 (we
measured between about 0.41 and 0.60 for 100 numbers and between about 0.47
and 0.53 for 500 numbers), so on random inputs the adaptive mode switches
between the medium and the complex strategy depending on which side of 0.5
the input falls. Both stay in the same range of operations, which is why
the adaptive results below lie between the two. Our simple strategy does not
take advantage of an almost sorted input beyond the shortest-rotation choice,
so it is the weakest strategy in absolute numbers, and it is only used when
the disorder is below 0.2.

The cost of computing the disorder (O(n^2) comparisons) and the ranks is CPU
work on the input and is not counted in the operation model.

## Benchmarks

Measured on random permutations with the default (adaptive) mode:

| n | runs | average | worst |
|---|------|---------|-------|
| 100 | 60 | 899 | 1084 |
| 500 | 40 | 7116 | 7539 |

Per strategy (random permutations):

| n | simple (average) | medium (average) | complex |
|---|------------------|------------------|---------|
| 100 | 1463 | 785 | 1084 |
| 500 | 32574 | 7417 | 6784 |

The sorted result was verified for every run by replaying the printed
operations on the input, and memory was checked with valgrind (no leaks).

## Project structure

```
Makefile
push_swap.h
main.c            entry point
arg.c, pars.c     argument parsing and error handling
normalize.c       replaces values by their ranks
order.c           is_sorted, disorder, adaptive selection
strategy.c        runs the selected strategy
simple.c          minimum extraction
medium.c          chunk-based sort
complex.c         radix sort
bench.c           --bench report
push_swap_utils.c, ft_split.c   helper functions
moves/            the eleven operations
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
