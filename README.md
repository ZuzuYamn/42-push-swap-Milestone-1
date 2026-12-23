*This project has been created as part of the 42 curriculum by pakiki, jyammine.*

# push_swap

## Description

`push_swap` is an algorithmic sorting project in C. Given a list of integers on stack **a**, the program outputs a short sequence of stack operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`) to sort them in ascending order using an auxiliary stack **b**.

This implementation ranks inputs, measures initial disorder using a Fenwick tree, and supports four sorting strategies—**Selection Sort** ($O(n^2)$), **Chunk Sort** ($O(n\sqrt{n})$), **3-Way Quick Sort** ($O(n \log n)$), and **LIS Insertion Sort** ($O(n)$ emitted operations when disorder is low and few elements move)—along with an **Adaptive** mode that selects the strategy based on disorder and a `--bench` flag that prints performance metrics to `stderr`.

The bonus program **`checker`** reads instructions from `stdin` via `get_next_line`, executes them on the input stack, and verifies whether stack **a** is sorted and stack **b** is empty (`OK` / `KO`).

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

- `make clean` — removes object files (mandatory and bonus).
- `make fclean` — removes object files, `libft.a`, `push_swap`, and `checker`.
- `make re` — rebuilds the project from scratch.

### Execution

#### `push_swap`

```bash
./push_swap [FLAGS] <list of integers>
```

**Available flags:**

- `--adaptive` *(default)* — selects the algorithm based on input disorder (LIS if `< 0.2`, Chunk if `< 0.5`, Quick Sort otherwise; small sorter for `n <= 5`).
- `--simple` — forces Selection Sort.
- `--medium` — forces Chunk Sort.
- `--complex` — forces 3-Way Quick Sort.
- `--bench` — prints disorder percentage, strategy, complexity class, and per-operation counts to `stderr`.

#### `checker` (Bonus)

```bash
./checker <list of integers>
```

Reads operations from `stdin` (one per line, terminated with `\n`) and prints `OK` if stack **a** is sorted and stack **b** is empty, `KO` otherwise, or `Error` to `stderr` (exit status `1`) on invalid input or instructions. Because `checker` shares `parse_args` with `push_swap`, valid strategy and `--bench` flags are accepted and ignored, while unknown, duplicate, or conflicting strategy flags produce `Error`.

Empty and whitespace-only arguments (such as `""`, `"   "`, or `3 "" 1`) print `Error` to `stderr` and exit with status `1` in both programs; invoking either program with no arguments or only valid flags exits `0` silently.

**Examples:**

```bash
./push_swap 3 2 1 5 4
./push_swap --bench 4 67 3 87 23
./push_swap --complex "10 -5 42 0 7"
ARG=$(shuf -i 0-99 -n 100 | tr '\n' ' '); ./push_swap --bench $ARG | ./checker $ARG
```

---

## Algorithm Selection & Justification

| Mode / Condition | Algorithm | Complexity Class | Rationale |
| --- | --- | --- | --- |
| `--adaptive` (`n <= 5`) | Small Sorter (`sort_small`) | Fixed-size | Extracts minimums to `b` and finishes the last 3 with `sort_three`, keeping exhaustive worst cases at `2` ops (`n=3`), `6` ops (`n=4`), and `10` ops (`n=5`). |
| `--simple` | Selection Sort (`sort_select`) | $O(n^2)$ | Minimal baseline that rotates the next smallest rank to the top of `a` and pushes it to `b`, serving as a simple correctness reference. |
| `--adaptive` (disorder `< 0.2`) | LIS Insertion (`sort_lis`) | $O(n)$ *(low-disorder moves)* | Keeps the Longest Increasing Subsequence untouched in `a`, pushes only displaced elements to `b`, and greedily reinserts each at its lowest rotation cost. Computing the LIS with patience sorting takes $O(n \log n)$ CPU time, while emitted stack moves stay small when few elements are out of order. |
| `--medium` or `--adaptive` (`0.2 <= disorder < 0.5`) | Chunk Sort (`sort_chunk`) | $O(n\sqrt{n})$ | Pushes elements into `b` through a sliding window of width $\approx 1.5\sqrt{n}$ (`(int_sqrt(n) * 3) / 2`), rotating smaller values toward the bottom of `b` with `rb`, then pulls ranks back largest-first with look-ahead swaps. Lower constant overhead beats recursive partitioning on moderate disorder. |
| `--complex` or `--adaptive` (`disorder >= 0.5`) | 3-Way Quick Sort (`sort_quick`) | $O(n \log n)$ | Recursively splits chunks across all four stack ends (`TOP_A`, `BOT_A`, `TOP_B`, `BOT_B`) into thirds, reducing recursion depth from $\log_2 n$ to $\log_3 n$, and resolves base chunks of size $\le 3$ at `TOP_A`. Scales reliably on heavily shuffled inputs. |

**Disorder metric and cutoffs:** Disorder is computed in $O(n \log n)$ CPU time using a Fenwick tree as `inversions / (n * (n - 1) / 2)`. Inputs below `0.2` already contain a long ordered backbone suited to LIS preservation; inputs between `0.2` and `0.5` benefit from Chunk Sort's lower constant factor; inputs at or above `0.5` approach uniform randomness, where 3-Way Quick Sort achieves tighter asymptotic scaling.

**Operation history optimization:** Every move passes through `exec_op` and `log_op`, which immediately cancels adjacent inverse pairs (`pa`/`pb`, `ra`/`rra`, `rb`/`rrb`, `rr`/`rrr`, `sa`/`sa`, `sb`/`sb`, `ss`/`ss`) and fuses adjacent compatible pairs (`sa`+`sb` → `ss`, `ra`+`rb` → `rr`, `rra`+`rrb` → `rrr`) before buffering output.

---

## Benchmarks & Verification

### Operation Counts (Measured)

| Test Case | Strategy / Flag | Ops | Verification |
| --- | --- | --- | --- |
| `n = 3` (all 6 permutations) | `--adaptive` | max `2` (`<= 3`, worst: `1 3 2`) | `checker` OK |
| `n = 4` (all 24 permutations) | `--adaptive` | max `6` (`<= 12`, worst: `3 2 1 4`) | `checker` OK |
| `n = 5` (all 120 permutations) | `--adaptive` | max `10` (`<= 12`, worst: `2 3 1 5 4`) | `checker` OK |
| `n = 100` (20 random runs) | `--adaptive` | avg `618` (range `518–693`) | `checker` & `checker_linux` 20/20 OK |
| `n = 500` (20 random runs) | `--adaptive` | avg `4907` (range `4384–5549`) | `checker` & `checker_linux` 20/20 OK |
| `n = 100` (disorder `0.51%`) | `--adaptive` (`LIS` / `O(n)`) | `196` | `checker_linux` OK |
| `n = 100` (disorder `35.76%`) | `--adaptive` (`Chunk` / `O(n*sqrt(n))`) | `315` | `checker_linux` OK |
| `n = 100` (disorder `35.76%`) | `--complex` (`O(n log n)`) | `638` | `checker_linux` OK |
| `n = 100` (disorder `50.40%`) | `--simple` / `--medium` / `--complex` | `1584` / `576` / `672` | `checker_linux` OK |
| `n = 500` (disorder `51.91%`) | `--simple` / `--medium` / `--complex` | `33362` / `4899` / `4447` | `checker_linux` OK |

*Note:* Scaling from `n = 100` to `n = 500` on the single-run comparison above measured roughly `21.1×` for `--simple` (theoretical $O(n^2)$: ~`25×`), `8.5×` for `--medium` (theoretical $O(n\sqrt{n})$: ~`11.2×`), and `6.6×` for `--complex` (theoretical $O(n \log n)$: ~`6.7×`).

### Compliance & Edge Cases

- **Edge-case suite (`test_push_swap.sh`, `EMPTY_EXPECT=error`):** `153 passed, 0 failed` covering sizes `0–5` (all permutations of `3–5`), quoted/whitespace inputs, empty and whitespace-only strings, duplicates (`0`/`-0`/`+0`, leading zeros), `INT_MIN`/`INT_MAX` boundaries and overflow (including `2^32` wrap checks), non-numeric tokens, invalid/conflicting/trailing flags, and malformed `checker` instructions.
- **Memory safety (Valgrind `--leak-check=full --show-leak-kinds=all`):** `0 bytes in 0 blocks` in use at exit and `0 errors` across `push_swap` (7 allocs, 7 frees), normal `checker` (976 allocs, 976 frees), and early-exit invalid-instruction `checker` with buffered trailing input (13 allocs, 13 frees).
- **Norminette:** All 35 root files (`*.c`, `*.h`) and all 44 `libft` files (43 `.c` files and `libft.h`) report `OK!`.
- **Build:** `make`, `make bonus`, `make clean`, `make fclean`, and `make re` compile cleanly with `-Wall -Wextra -Werror` and do not relink unnecessarily.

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
| `t_ps` | `a`, `b`, `history`, `len`, `capacity`, `inversions`, `pairs`, `count`, `mode`, `algo`, `bench` | The whole program state. Passed to most functions, avoiding global variables. |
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
| `static void log_grow(t_ps *ps)` | Doubles the history buffer (`capacity * 2 + 1024`) when full. | void (calls `fatal_error` on failure). |
| `char *op_name(int op)` | Returns the printed text for an operation (e.g. `"ra"`). | `char *`: read-only string. |

### 4. Input parsing (`parse.c`, `parse_num.c`, `parse_flags.c`, `main.c`)

| Function | Used for | Returns |
| ----- | ----- | ----- |
| `int is_space(char chr)` | Checks for space and whitespace characters 9 to 13. | `int`: 1 if whitespace, 0 otherwise. |
| `int read_number(const char **cursor, int *out)` | Reads one integer token, rejecting non-digits and int overflow. | `int`: 1 on success, 0 on error. |
| `int parse_string(const char *str, t_input *input)` | Reads all space-separated integers inside one argument. | `int`: 1 if valid, 0 otherwise. |
| `int is_flag(const char *arg)` | Checks whether an argument starts with `--`. | `int`: 1 if flag, 0 otherwise. |
| `static int set_strategy(t_input *input, int strategy)` | Records the requested strategy and rejects a second strategy flag. | `int`: 1 on success, 0 if already set. |
| `int set_flag(t_input *input, const char *str)` | Handles strategy flags and `--bench`, rejecting unknown, duplicate, or conflicting strategy flags (repeated `--bench` is allowed). | `int`: 1 if accepted, 0 otherwise. |
| `static int count_tokens(const char *str)` | Counts whitespace-separated numeric tokens in an argument. | `int`: token count. |
| `static int scan_args(int argc, char **argv, t_input *input)` | First pass: parses flags and counts total integer tokens. | `int`: total count, or -1 on invalid flag. |
| `int parse_args(int argc, char **argv, t_input *input)` | Scans arguments, allocates `values`, and parses all non-flag arguments. | `int`: 1 on success, 0 on error. |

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

- **Dispatch (`solve.c`):** `pick_algo` and `solve` select the algorithm from flags or disorder (`< 0.2` → LIS, `< 0.5` → Chunk, else Quick; `n <= 5` under adaptive → `sort_small`).
- **Small Sorter (`sort_small.c`):** `sort_small` handles `n <= 5` by pushing minimums to `b` and sorting the remaining 3 with `sort_three`.
- **Selection Sort (`sort_select.c`, `select_helpers.c`):** `sort_select` repeatedly rotates the next smallest rank to the top of `a` and pushes it to `b`.
- **Chunk Sort (`sort_chunk.c`, `sort_chunk2.c`):** `int_sqrt`, `nearest_in_window`, `push_phase`, `second_is_closer`, `pull_phase`, and `sort_chunk` push elements to `b` using a sliding window of `(int_sqrt(n) * 3) / 2`, then pull the largest back with look-ahead swaps.
- **3-Way Quick Sort (`quick_move.c`, `quick_split.c`, `quick_easy.c`, `sort_quick.c`):** `set_chunk`, `destination_of`, `init_parts`, `split_chunk`, `peek`, `move_to`, `quick_small_chunk`, `sort_top_three`, `quick_recursive`, and `sort_quick` recursively partition chunks across all four stack ends (`TOP_A`, `BOT_A`, `TOP_B`, `BOT_B`) into thirds and sort base chunks of size $\le 3$ at `TOP_A`.
- **LIS Insertion (`lis.c`, `lis_plan.c`, `lis_run.c`, `sort_lis.c`):** `sort_lis` keeps the Longest Increasing Subsequence in `a`, pushes all other elements to `b`, and greedily inserts each element back at its cheapest rotation cost.

### 7. Benchmark report & utilities (`bench.c`, `bench_names.c`, `utils.c`)

| Function | Used for | Returns |
| ----- | ----- | ----- |
| `void put_disorder(t_ps *ps)` | Prints `[bench] disorder: XX.XX%` to `stderr`. | void. |
| `void put_count(int op, long number, char *separator)` | Prints a single operation counter entry to `stderr`. | void. |
| `static void put_strategy(t_ps *ps)` | Prints `[bench] strategy: <Mode> / <Big-O>` to `stderr`. | void. |
| `static void print_counts(long *counts)` | Prints both rows of per-operation counts (`sa`–`pb`, `ra`–`rrr`) to `stderr`. | void. |
| `void print_bench(t_ps *ps)` | Tallies `ps->history` and prints the full benchmark report to `stderr`. | void. |
| `char *cls_name(int mode)` | Returns `"Adaptive"`, `"Simple"`, `"Medium"`, or `"Complex"`. | `char *`: read-only string. |
| `char *big_o(int algo)` | Returns `"O(n^2)"`, `"O(n)"`, `"O(n*sqrt(n))"`, or `"O(n log n)"`. | `char *`: read-only string. |
| `int str_equal(const char *first, const char *second)` | Compares two C strings for equality. | `int`: 1 if equal, 0 otherwise. |
| `void fatal_error(t_ps *ps)` | Prints `Error\n` to `stderr`, frees `t_ps`, and exits with status 1. | void (does not return). |

### 8. Bonus checker & line reader (`checker_bonus.c`, `get_next_line.c`, `get_next_line_utils.c`)

| Function | File | Used for | Returns |
| ----- | ----- | ----- | ----- |
| `static int match_op(const char *line)` | `checker_bonus.c` | Matches a `stdin` line against the 11 valid operation names (requiring exact trailing `\n`). | `int`: an `e_op` value, or -1 if invalid. |
| `static int read_and_exec(t_ps *ps)` | `checker_bonus.c` | Reads instructions from `stdin` via `get_next_line(0)`, executes each with `exec_op`, and calls `get_next_line(-1)` before returning on an invalid instruction to free any buffered remainder. | `int`: 1 on EOF, 0 on invalid instruction. |
| `static int checker_error(t_input *input, t_ps *ps)` | `checker_bonus.c` | Prints `Error\n` to `stderr` and frees `input->values` and/or `ps`. | `int`: 1. |
| `int main(int argc, char **argv)` | `checker_bonus.c` | Parses input, runs `read_and_exec`, and prints `OK` or `KO` to `stdout`. | `int`: 0 on success, 1 on error. |
| `char *get_next_line(int fd)` | `get_next_line.c` | Reads one `\n`-terminated line from `fd`; when called with `fd < 0`, frees the static remainder buffer `buf` and resets it to `NULL`. | `char *`: allocated line, or `NULL` on EOF/error/cleanup. |
| `static char *read_until_nextline(int fd, char *buf)` | `get_next_line.c` | Reads chunks of `BUFFER_SIZE` bytes until a newline or EOF is reached. | `char *`: updated buffer, or `NULL` on error. |
| `static size_t get_line_len(const char *buf)` | `get_next_line.c` | Measures line length up to and including `\n` if present. | `size_t`: line length. |
| `static char *check_line(char *buf)` | `get_next_line.c` | Allocates and copies the next line out of `buf`. | `char *`: allocated line, or `NULL`. |
| `ft_nstrjoin`, `trim_buf`, `dup_from_index` | `get_next_line_utils.c` | Buffer concatenation and trimming helpers used by `get_next_line` to preserve unread bytes across calls. | `char *`. |

---

## Contributions

- **pakiki:** The stack setup and the basic push, swap and operation-printing helpers, the parsing of flags and characters (checking for flags and whitespace, reading signs, and printing the error message), the duplicate and rank checks, initialisation and cleanup of the program state, buffered output, strategy selection, the small sorter, chunk sort, the 3-way quick sort on two stacks, the benchmark helpers, `checker_bonus.c`, and `get_next_line.c`.

- **jyammine:** The stack reading, removal and rotation functions, executing rotations, operation logging with cancellation and fusion, the parsing of numbers and arguments (reading each number, handling multiple numbers in one argument, counting them, and scanning the arguments), Hoare quicksort, filling stack a at startup, the Fenwick tree inversion counter, selection sort, history shortening, the LIS insertion sort, and the bench report.

---

## Resources

- **Fenwick Tree (Binary Indexed Tree):** [CP-Algorithms — Fenwick Tree](https://cp-algorithms.com/data_structures/fenwick.html)
- **Longest Increasing Subsequence (Patience Sorting):** [CP-Algorithms — Longest Increasing Subsequence](https://cp-algorithms.com/sequences/longest_increasing_subsequence.html)
- **42 Norminette:** [42 School Norm Documentation](https://github.com/42School/norminette)

### AI Usage

AI tools were used to help create the visual simulator (`simulator_easy.html`), assist with debugging, generate the bash edge-case test script, and review/update this `README.md`.