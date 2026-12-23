*This project has been created as part of the 42 curriculum by pakiki, jyammine.*

# push_swap

## Description

`push_swap` is an algorithmic sorting project in C. Given a list of integers on stack **a**, the program outputs the shortest possible sequence of stack operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`) to sort them in ascending order using an auxiliary stack **b**.

This implementation ranks inputs, measures initial disorder using a Fenwick tree, and supports four sorting strategies—**Selection Sort** ($O(n^2)$), **Chunk Sort** ($O(n\sqrt{n})$), **3-Way Quick Sort** ($O(n \log n)$), and **LIS Insertion Sort** ($O(n)$ on low-disorder inputs)—along with an **Adaptive** mode that selects the best algorithm based on disorder and a `--bench` flag that prints performance metrics to `stderr`.

The bonus program **`checker`** reads instructions from `stdin`, executes them on the input stack, and verifies whether stack **a** is sorted and stack **b** is empty (`OK` / `KO`).

---

## Instructions

### Compilation

Compile the mandatory `push_swap` binary (including `libft`):

```bash
make
```

Compile the bonus `checker` binary:

```bash
make bonus
```

Other available targets:

* `make clean` — removes object files (mandatory and bonus).
* `make fclean` — removes object files, `push_swap`, and `checker`.
* `make re` — rebuilds the project from scratch.

### Execution

#### `push_swap`

```bash
./push_swap [FLAGS] <list of integers>
```

**Available flags:**

* `--adaptive` *(default)* — selects the algorithm based on input disorder (LIS if `< 0.2`, Chunk if `< 0.5`, Quick Sort otherwise; small sorter for `n <= 5`).
* `--simple` — forces Selection Sort.
* `--medium` — forces Chunk Sort.
* `--complex` — forces 3-Way Quick Sort.
* `--bench` — prints disorder percentage, strategy, complexity class, and per-operation counts to `stderr`.

#### `checker` (Bonus)

```bash
./checker <list of integers>
```

Reads operations from `stdin` (one per line) and prints `OK` if stack **a** is sorted and stack **b** is empty, `KO` otherwise, or `Error` to `stderr` on invalid input/instructions.

**Examples:**

```bash
./push_swap 3 2 1 5 4
./push_swap --bench 4 67 3 87 23
./push_swap --complex "10 -5 42 0 7"
ARG=$(shuf -i 0-99 -n 100 | tr '\n' ' '); ./push_swap --bench $ARG | ./checker $ARG
```

---

## Architecture & Implementation Details

> `"void"` means the function returns nothing. A `-1` or `0` return that signals failure is listed as such.

### Shared vocabulary

| Term | Meaning in this project |
| ----- | ----- |
| **Stack a / b** | The two stacks. Operations move numbers between them. The goal is for `a` to hold `0..n-1` in ascending order from top to bottom. |
| **Top / bottom** | The top is the first element (depth 0). The bottom is the last element. |
| **Rank** | A value replaced by its position in the sorted list (`0` to `n-1`). Every algorithm sorts ranks, never raw numbers. |
| **Inversion** | A pair of positions `i < j` where the element at `i` is bigger than the element at `j`. |
| **Disorder** | Inversions divided by all pairs `n(n-1)/2`. `0` means sorted, `1` means reverse-sorted. |
| **Pairs** | `n(n-1)/2`, the number of all possible pairs. It is the denominator of disorder. |
| **Window** | In chunk sort, the range of values eligible to move to `b` right now. |
| **Chunk** | In quick sort, a run of consecutive ranks stored together at one location. |
| **Third** | One of the three parts a chunk is split into: smallest, middle, largest. |
| **LIS** | Longest increasing subsequence: the longest set of elements, in stack order, whose ranks increase. Those elements can stay in `a` while the rest move. |
| **History** | The list of operations performed so far. The printed output is the history. |
| **Fenwick tree** | An array where index `i` stores a partial count, so that prefix counts and updates each take $O(\log n)$. Used to count inversions. |
| **Circular buffer** | An array used as a ring: index wraps around with modulo, so rotating a stack moves no data. |

### Shared types

#### Enums

| Name | Values | Used for |
| ----- | ----- | ----- |
| `e_op` | `SA, SB, SS, PA, PB, RA, RB, RR, RRA, RRB, RRR, OP_COUNT` | The 11 operations. `OP_COUNT` is the number of them, used to size the per-operation counters in `--bench`. |
| `e_mode` | `M_ADAPTIVE, M_SIMPLE, M_MEDIUM, M_COMPLEX` | The strategy the user asked for, from the flags. |
| `e_algo` | `A_SELECT, A_LIS, A_CHUNK, A_QUICK` | The algorithm actually run. Differs from the mode when `--adaptive` chooses by disorder. |
| `e_loc` | `TOP_A, BOT_A, TOP_B, BOT_B` | Where a chunk sits: which end of which stack. Quick sort uses it to know which operations reach the elements. |

#### Structs

| Name | Fields | Used for |
| ----- | ----- | ----- |
| `t_stack` | `data`, `capacity`, `head`, `size` | One stack, implemented as a circular buffer. |
| `t_input` | `values`, `count`, `mode`, `strategy_set`, `bench` | What the parser produces, before ranking. |
| `t_ps` | `a`, `b`, `history`, `len`, `capacity`, `inversions`, `pairs`, `count`, `mode`, `algo`, `bench` | The whole program state. Passed to almost every function, so there are no globals. |
| `t_chunk` | `loc`, `low`, `size` | A chunk for quick sort. For example, `loc = TOP_A, low = 0, size = 9` means the top 9 elements of `a` are ranks 0 to 8. |
| `t_plan` | `a_index`, `b_index`, `mode`, `cost` | One way to insert an element of `b` into `a`, used by LIS insertion. |

---

## Module Breakdown

### 1. Core data & build (`push_swap.h`, `Makefile`)

| Name | Kind | Used for |
| ----- | ----- | ----- |
| `push_swap.h` | header | Declares every type and function prototype (with named parameters per Norminette). |
| `Makefile` | build file | Compiles `libft`, `push_swap`, and the bonus `checker` with `-Wall -Wextra -Werror`. |

### 2. Stacks as circular buffers (`stack.c`, `stack2.c`)

| Function | Used for | Returns |
| ----- | ----- | ----- |
| `int stack_init(t_stack *stack, int capacity)` | Allocates the array and sets `head = 0`, `size = 0`. | `int`: 1 on success, 0 on allocation failure. |
| `int stack_at(t_stack *stack, int i)` | Reads the element at depth `i` (0 is top) as `data[(head + i) % capacity]`. | `int`: the value at depth `i`. |
| `void stack_push_front(t_stack *stack, int value)` | Adds a value on top, moving `head` back one and increasing `size`. | void. |
| `int stack_pop_front(t_stack *stack)` | Removes and returns the top value, advancing `head`. | `int`: the removed top value. |
| `void stack_push_back(t_stack *stack, int value)` | Adds a value at the bottom (`head + size`). Used while building a stack. | void. |
| `int stack_pop_back(t_stack *stack)` | Removes and returns the bottom element. | `int`: the removed bottom value. |
| `void stack_rotate(t_stack *stack)` | `ra` / `rb`: moves the top element to the bottom. | void. |
| `void stack_reverse_rotate(t_stack *stack)` | `rra` / `rrb`: moves the bottom element to the top. | void. |
| `void stack_swap(t_stack *stack)` | `sa` / `sb`: swaps the top two elements. | void. |

### 3. Operations & history optimization (`ops.c`, `op_name.c`, `log.c`)

| Function | Used for | Returns |
| ----- | ----- | ----- |
| `static void do_swap(t_ps *ps, int op)` | Applies `sa`, `sb`, or `ss`. | void. |
| `static void do_push(t_ps *ps, int op)` | Applies `pa` or `pb`. | void. |
| `static void do_rot(t_ps *ps, int op)` | Applies `ra`, `rb`, `rr`, `rra`, `rrb`, or `rrr`. | void. |
| `void exec_op(t_ps *ps, int op)` | Single entry point for every move: applies and records the operation. | void. |
| `void log_op(t_ps *ps, int op)` | Appends `op` to `history` with inverse cancellation and pair fusion. | void. |
| `static int inverse_op(int op)` | Returns the operation that undoes `op`. | `int`: an `e_op` value. |
| `static int fuse_ops(int previous, int current)` | Fuses `sa`+`sb` → `ss`, `ra`+`rb` → `rr`, `rra`+`rrb` → `rrr`. | `int`: an `e_op` value, or -1. |
| `static void log_grow(t_ps *ps)` | Doubles the history buffer when full. | void (calls `fatal_error` on failure). |
| `char *op_name(int op)` | Returns the printed text for an operation (e.g. `"ra"`). | `char *`: read-only string. |

### 4. Input parsing (`parse.c`, `parse_num.c`, `parse_flags.c`, `main.c`)

| Function | Used for | Returns |
| ----- | ----- | ----- |
| `int is_space(char chr)` | Checks for space and whitespace characters 9 to 13. | `int`: 1 if whitespace, 0 otherwise. |
| `int read_number(const char **cursor, int *out)` | Reads one integer token, rejecting non-digits and int overflow. | `int`: 1 on success, 0 on error. |
| `int parse_string(const char *str, t_input *input)` | Reads all space-separated integers inside one argument. | `int`: 1 if valid, 0 otherwise. |
| `int is_flag(const char *arg)` | Checks whether an argument starts with `--`. | `int`: 1 if flag, 0 otherwise. |
| `int set_flag(t_input *input, const char *str)` | Handles strategy flags and `--bench`, rejecting duplicates/unknowns. | `int`: 1 if accepted, 0 otherwise. |
| `int parse_args(int argc, char **argv, t_input *input)` | Scans arguments, allocates `values`, and parses all numbers. | `int`: 1 on success, 0 on error. |

### 5. Ranking, initialization & disorder (`rank.c`, `init.c`, `init2.c`, `disorder.c`, `output.c`)

| Function | Used for | Returns |
| ----- | ----- | ----- |
| `void quick_sort_int(int *array, int low, int high)` | In-place quicksort on a copy of the input values ($O(\log n)$ stack depth). | void. |
| `int has_duplicate(int *sorted, int count)` | Checks adjacent elements in the sorted copy for duplicates. | `int`: 1 if duplicate, 0 otherwise. |
| `int rank_of(int *sorted, int count, int value)` | Binary search returning the 0-based rank of `value`. | `int`: rank in `0..count-1`. |
| `int ps_init(t_ps *ps, t_input *input)` | Ranks values, rejects duplicates, builds stack `a`, counts inversions. | `int`: 1 on success, 0 on failure. |
| `void ps_free(t_ps *ps)` | Frees both stacks and the history buffer. | void. |
| `long count_inversions(t_stack *stack)` | Counts inversions in $O(n \log n)$ using a Fenwick tree. | `long`: inversions, or -1 on error. |
| `void print_ops(t_ps *ps)` | Buffers all recorded operations and writes them to `stdout`. | void. |

### 6. Strategy dispatch & sorting algorithms

* **Dispatch (`solve.c`):** `solve` selects the algorithm from flags or disorder (`< 0.2` → LIS, `< 0.5` → Chunk, else Quick; `n <= 5` under adaptive → `sort_small`).
* **Small Sorter (`sort_small.c`):** `sort_small` handles `n <= 5` by pushing minimums to `b` and sorting the remaining 3 with `sort_three`.
* **Selection Sort (`sort_select.c`, `select_helpers.c`):** `sort_select` repeatedly rotates the next smallest rank to the top of `a` and pushes it to `b`.
* **Chunk Sort (`sort_chunk.c`, `sort_chunk2.c`):** `sort_chunk` pushes elements to `b` using a sliding window of $\approx 1.5\sqrt{n}$, then pulls the largest back with look-ahead swaps.
* **3-Way Quick Sort (`quick_move.c`, `quick_split.c`, `quick_easy.c`, `sort_quick.c`):** `sort_quick` recursively partitions chunks across all four stack ends (`TOP_A`, `BOT_A`, `TOP_B`, `BOT_B`) into thirds, sorting base chunks of size $\le 3$ at `TOP_A`.
* **LIS Insertion (`lis.c`, `lis_plan.c`, `lis_run.c`, `sort_lis.c`):** `sort_lis` keeps the Longest Increasing Subsequence in `a`, pushes all other elements to `b`, and greedily inserts each element back at its cheapest rotation cost.

### 7. Benchmark report & utilities (`bench.c`, `bench_names.c`, `utils.c`)

| Function | Used for | Returns |
| ----- | ----- | ----- |
| `void print_bench(t_ps *ps)` | Prints disorder, strategy, Big-O class, and per-operation counts to `stderr`. | void. |
| `char *cls_name(int mode)` | Returns `"Adaptive"`, `"Simple"`, `"Medium"`, or `"Complex"`. | `char *`: read-only string. |
| `char *big_o(int algo)` | Returns the complexity class string for the executed algorithm. | `char *`: read-only string. |
| `int str_equal(const char *first, const char *second)` | Compares two C strings for equality. | `int`: 1 if equal, 0 otherwise. |
| `void fatal_error(t_ps *ps)` | Prints `Error\n` to `stderr`, frees `t_ps`, and exits with status 1. | void (does not return). |

### 8. Bonus checker (`checker_bonus.c`)

| Function | Used for | Returns |
| ----- | ----- | ----- |
| `static int match_op(const char *line)` | Matches a `stdin` line against the 11 valid operation names (requiring trailing `\n`). | `int`: an `e_op` value, or -1 if invalid. |
| `static int read_and_exec(t_ps *ps)` | Reads instructions from `stdin` via `get_next_line` and executes each with `exec_op`. | `int`: 1 on EOF, 0 on invalid instruction. |
| `int main(int argc, char **argv)` | Parses input, runs `read_and_exec`, and prints `OK` or `KO` to `stdout`. | `int`: 0 on success, 1 on error. |

---

## Contributions

## Contributions

## Contributions

* **pakiki:** The stack setup and the basic push, swap and operation-printing helpers, the parsing of flags and characters (checking for flags and whitespace, reading signs, and printing the error message), the duplicate and rank checks, initialisation and cleanup of the program state, buffered output, strategy selection, the small sorter, chunk sort, the 3-way quick sort on two stacks, and the benchmark helpers.

* **jyammine:** The stack reading, removal and rotation functions, executing rotations, operation logging with cancellation and fusion, the parsing of numbers and arguments (reading each number, handling multiple numbers in one argument, counting them, and scanning the arguments), Hoare quicksort, filling stack a at startup, the Fenwick tree inversion counter, selection sort, history shortening, the LIS insertion sort, and the bench report.

---

## Resources

* **Fenwick Tree (Binary Indexed Tree):** [CP-Algorithms — Fenwick Tree](https://cp-algorithms.com/data_structures/fenwick.html)
* **Longest Increasing Subsequence (Patience Sorting):** [CP-Algorithms — Longest Increasing Subsequence](https://cp-algorithms.com/sequences/longest_increasing_subsequence.html)
* **42 Norminette:** [42 School Norm Documentation](https://github.com/42School/norminette)

---
## AI Usage

AI tools were used to help create the visual simulator (`simulator_easy.html`), which lets you step through the operations on a graphical view of the two stacks. The sorting algorithms, parsing, and the rest of the C code were written by the team.