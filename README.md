# Steps to follow

"void" means the function returns nothing. A `-1` or `0` return that signals failure is listed as such.

---

## Shared vocabulary

| Term | Meaning in this project |
|---|---|
| **Stack a / b** | The two stacks. Operations move numbers between them. The goal is for a to hold 0..n-1 in ascending order from top to bottom. |
| **Top / bottom** | The top is the first element (depth 0). The bottom is the last element. |
| **Rank** | A value replaced by its position in the sorted list (0 to n-1). Every algorithm sorts ranks, never raw numbers. |
| **Inversion** | A pair of positions i < j where the element at i is bigger than the element at j. |
| **Disorder** | Inversions divided by all pairs n(n-1)/2. 0 means sorted, 1 means reverse-sorted. |
| **Pairs** | n(n-1)/2, the number of all possible pairs. It is the denominator of disorder. |
| **Window** | In chunk sort, the range of values eligible to move to b right now. |
| **Chunk** | In quick sort, a run of consecutive ranks stored together at one location. |
| **Third** | One of the three parts a chunk is split into: smallest, middle, largest. |
| **LIS** | Longest increasing subsequence: the longest set of elements, in stack order, whose ranks increase. Those elements can stay in a while the rest move. |
| **History** | The list of operations performed so far. The printed output is the history. |
| **Fenwick tree** | An array where index i stores a partial count, so that prefix counts and updates each take O(log n). Used to count inversions. |
| **Circular buffer** | An array used as a ring: index wraps around with modulo, so rotating a stack moves no data. |

---

## Shared types

### Enums

| Name | Values | Used for |
|---|---|---|
| `e_op` | `SA, SB, SS, PA, PB, RA, RB, RR, RRA, RRB, RRR`, `OP_COUNT` | The 11 operations. `OP_COUNT` is the number of them, used to size the per-operation counters in `--bench`. |
| `e_mode` | `M_ADAPTIVE, M_SIMPLE, M_MEDIUM, M_COMPLEX` | The strategy the user asked for, from the flags. |
| `e_algo` | `A_SELECT, A_LIS, A_CHUNK, A_QUICK` | The algorithm actually run. Differs from the mode when `--adaptive` chooses by disorder. |
| `e_loc` | `TOP_A, BOT_A, TOP_B, BOT_B` | Where a chunk sits: which end of which stack. Quick sort uses it to know which operations reach the elements. |

### Structs

| Name | Fields | Used for |
|---|---|---|
| `t_stack` | `data` (array), `capacity` (maximum elements the array can hold), `head` (index of the top), `size` (elements currently in use) | One stack, as a circular buffer. |
| `t_input` | `values` (parsed numbers), `count` (how many), `mode` (chosen strategy), `strategy_set` (1 once a strategy flag was given), `bench` (1 if `--bench`) | What the parser produces, before ranking. |
| `t_ps` | `a`, `b` (the stacks), `history` (operations buffer), `len` (operations recorded), `capacity` (size of the history buffer, in operations), `inversions`, `pairs`, `count` (n), `mode`, `algo`, `bench` | The whole program state. Passed to almost every function, so there are no globals. |
| `t_chunk` | `loc` (where it is), `low` (smallest rank in it), `size` (how many) | A chunk for quick sort. For example, `loc = TOP_A, low = 0, size = 9` means the top 9 elements of a are ranks 0 to 8. |
| `t_plan` | `a_index`, `b_index` (positions to align), `mode` (which of the 4 alignments), `cost` (number of operations) | One way to insert an element of b into a, used by LIS insertion. |

---

## 1. Define the data

Writes: `push_swap.h`, `Makefile`.

| Name | Kind | Used for | Returns |
|---|---|---|---|
| `push_swap.h` | header | Declares every type and every function so the `.c` files can call each other. | not applicable |
| `Makefile` | build file | Compiles all sources with `-Wall -Wextra -Werror` into `push_swap`. | not applicable |
| Prototypes | declarations | Promise to the compiler what each function takes and returns. The Norm requires named parameters. | not applicable |

---

## 2. Stacks as circular buffers

Writes: `stack.c`, `stack2.c`. Operates on `t_stack`.

| Function | Used for | Returns |
|---|---|---|
| P `int stack_init(t_stack *stack, int capacity)` | Allocates the array and sets `head = 0`, `size = 0`. | `int`: 1 on success, 0 if the allocation fails. |
| J `int stack_at(t_stack *stack, int i)` | Reads the element at depth `i` (0 is the top) as `data[(head + i) % capacity]`. Does not change the stack. | `int`: the value at depth `i`. |
| P `void stack_push_front(t_stack *stack, int value)` | Adds a value on top: moves `head` back one, writes there, increases `size`. | void. |
| J `int stack_pop_front(t_stack *stack)` | Removes the top: reads it, moves `head` forward one, decreases `size`. | `int`: the removed top value. |
| P `void stack_push_back(t_stack *stack, int value)` | Adds a value at the bottom, at index `head + size`. Used while building a stack. | void. |
| J `int stack_pop_back(t_stack *stack)` | Removes the bottom element. | `int`: the removed bottom value. |
| J `void stack_rotate(t_stack *stack)` | `ra` / `rb`: moves the top element to the bottom. | void. Does nothing if `size` is 1 or less. |
| J `void stack_reverse_rotate(t_stack *stack)` | `rra` / `rrb`: moves the bottom element to the top. | void. Does nothing if `size` is 1 or less. |
| P `void stack_swap(t_stack *stack)` | `sa` / `sb`: swaps the top two. | void. Does nothing if `size` is 1 or less. |

---

## 3. Apply and record operations

Writes: `ops.c`, `op_name.c`, `log.c` (basic append only). Operates on `t_ps`.

| Function | Used for | Returns |
|---|---|---|
| P `static void do_swap(t_ps *ps, int op)` | Applies `sa`, `sb` or `ss` to the stacks. | void. |
| P `static void do_push(t_ps *ps, int op)` | Applies `pa` or `pb`. Does nothing if the source stack is empty. | void. |
| J `static void do_rot(t_ps *ps, int op)` | Applies `ra`, `rb`, `rr`, `rra`, `rrb` or `rrr`. | void. |
| J `void exec_op(t_ps *ps, int op)` | The one entry point for every move. Applies the operation to the stacks, then records it. All sorting code calls this, never the stack functions directly. | void. |
| J `void log_op(t_ps *ps, int op)` | Appends `op` to `history`. Step 12 adds cancellation and fusion here. | void. |
| P `char *op_name(int op)` | Returns the printed text for an operation, such as `"ra"`. | `char *`: a read-only string. Never freed. |
| P `static char *name_low(int op)` | Helper for `op_name`: returns the names of the first five operations. | `char *`: a read-only string. |

---

## 4. Read the input

Writes: `parse.c`, `parse_num.c`, `main.c` (error exit). Operates on `t_input`.

| Function | Used for | Returns |
|---|---|---|
| P `int is_space(char chr)` | Checks for space and the whitespace characters 9 to 13. | `int`: 1 if whitespace, 0 otherwise. |
| P `static int read_sign(const char **cursor)` | Skips an optional `+` or `-` and returns the sign. | `int`: 1 or -1. |
| J `int read_number(const char **cursor, int *out)` | Reads one integer token into `*out`. Fails on letters, a trailing junk character, or a value outside the int range. | `int`: 1 on success, 0 on error. On error `*out` is not meaningful. |
| J `int parse_string(const char *str, t_input *input)` | Reads every integer inside one argument (an argument may hold several, separated by spaces). | `int`: 1 if at least one number was read and all were valid, 0 otherwise. |
| P `static int is_flag(const char *arg)` | Checks whether the argument starts with `--`. | `int`: 1 if it is a flag, 0 otherwise. |
| P `static int set_flag(t_input *input, const char *str)` | Handles `--simple`, `--medium`, `--complex`, `--adaptive`, `--bench`. Rejects a second strategy flag and unknown flags. | `int`: 1 if the flag was accepted, 0 if not. |
| J `static int count_tokens(const char *str)` | Counts the integers in one argument, so the array can be allocated once. | `int`: the count. |
| J `static int scan_args(int argc, char **argv, t_input *input)` | First pass over arguments: applies the flags and totals the integers. | `int`: the total number of integers, or -1 if a flag is invalid. |
| J `int parse_args(int argc, char **argv, t_input *input)` | Entry point. Runs the scan, allocates `values`, then reads every number in order. | `int`: 1 on success, 0 on error. |
| P`static int error_exit(t_input *input)` | Prints `Error` on stderr, frees the input array. | `int`: always 1, so `main` can `return (error_exit(...))`. |

---

## 5. Convert values to ranks

Writes: `rank.c`. Works on a copy of the values.

| Function | Used for | Returns |
|---|---|---|
| J `static int hoare_partition(int *array, int low, int high)` | Splits `array[low..high]` around a middle value. | `int`: the index where the array was split. |
| J `void quick_sort_int(int *array, int low, int high)` | Sorts an int array in place. Recurses on the smaller side first, so the recursion depth stays O(log n). | void. |
| P `int has_duplicate(int *sorted, int count)` | Checks neighbours in the sorted copy. Equal neighbours mean a repeated value. | `int`: 1 if a duplicate exists, 0 otherwise. |
| P `int rank_of(int *sorted, int count, int value)` | Binary search: finds the position of `value` in the sorted copy. That position is its rank. | `int`: the rank, between 0 and count-1. |

---

## 6. Build stack a

Writes: `init.c`, `main.c`. Uses `t_ps`.

| Function | Used for | Returns |
|---|---|---|
| J `static void init_fields(t_ps *ps, t_input *input)` | Sets all fields to a known start: empty stacks, empty history, `count = n`, `pairs = n(n-1)/2`, copies the mode and bench flags. | void. |
| J `static void fill_stack(t_ps *ps, t_input *input, int *sorted)` | Converts each input value to its rank and pushes it into a, in input order, so the first number is on top. | void. |
| P `int ps_init(t_ps *ps, t_input *input)` | Runs the whole setup: copies and sorts the values, rejects duplicates, creates the stacks, fills a, counts inversions. | `int`: 1 on success, 0 on failure (allocation, duplicate, or inversion count failed). |
| P `void ps_free(t_ps *ps)` | Frees both stacks and the history. | void. |
| `int main(int argc, char **argv)` | Runs parse, init, solve, print, and bench in order, then frees everything. | `int`: 0 on success, 1 on error. |

---

## 7. Print the operations

Writes: `output.c`.

| Function | Used for | Returns |
|---|---|---|
| P `static void write_all(const char *buf, size_t len)` | Calls `write` until every byte is out, because one `write` can write fewer bytes than asked. | void. |
| P `void print_ops(t_ps *ps)` | Builds the whole output in one buffer, one operation per line, then writes it once. | void. Prints nothing if the history is empty. |

---

## 8. Measure disorder

Writes: `disorder.c`. Uses the Fenwick tree.

| Function | Used for | Returns |
|---|---|---|
| J `static void fenwick_add(int *tree, int size, int i)` | Adds 1 at position `i`, moving up the tree in steps of the lowest set bit. | void. |
| J `static int fenwick_sum(int *tree, int i)` | Counts how many values are at positions up to `i`. | `int`: the prefix count. |
| J `long count_inversions(t_stack *stack)` | For each element, counts the earlier elements larger than it, using the tree. | `long`: the total inversions, or -1 if the allocation fails. |

Disorder is computed in `ps_init` as `inversions / pairs`. The bench report prints it as a percentage.

---

## 9. Choose the strategy

Writes: `solve.c`.

| Function | Used for | Returns |
|---|---|---|
| P `static int pick_algo(t_ps *ps)` | Flags win: simple gives `A_SELECT`, medium gives `A_CHUNK`, complex gives `A_QUICK`. With `--adaptive`, disorder below 0.2 gives `A_LIS`, below 0.5 gives `A_CHUNK`, otherwise `A_QUICK`. | `int`: one value of `e_algo`. |
| P `void solve(t_ps *ps)` | Records the chosen algorithm in `ps->algo`, returns at once if a is sorted, uses the small sorter for 5 or fewer numbers under `--adaptive`, otherwise runs the chosen sort. | void. |

---

## 10. Selection sort

Writes: `sort_select.c`, `helpers.c`.

| Function | Used for | Returns |
|---|---|---|
| J `int is_sorted(t_stack *stack)` | Checks that every element is smaller than the one below it. Used as the loop test. | `int`: 1 if sorted, 0 otherwise. |
| J `int find_pos(t_stack *stack, int value)` | Finds the index of a value (0 is the top). | `int`: the index. If the value is absent, returns `size`. |
| J `void rotate_to_top(t_ps *ps, int on_a, int pos)` | Brings the element at index `pos` to the top of a (if `on_a`) or b, using the shorter direction. | void. |
| J `int rotation_cost(t_stack *stack, int value)` | Counts the rotations `rotate_to_top` would need for `value`. Used to compare options. | `int`: the cost. Only call it for a value that is in the stack, because an absent value returns 0. |
| J `void sort_select(t_ps *ps)` | Repeatedly brings the next value (the rank equal to the current size of b) to the top of a and pushes it onto b. When a is sorted, pushes everything back. | void. |

---

## 11. Small sorter

Writes: `sort_small.c`.

| Function | Used for | Returns |
|---|---|---|
| P `static void sort_three(t_ps *ps)` | Sorts exactly three elements at the top of a with a fixed table of cases. | void. |
| P `void sort_small(t_ps *ps)` | For 5 or fewer: pushes the smallest elements to b until three remain, sorts those three, then pushes everything back. | void. |

---

## 12. Shorten the history

Writes: `log.c` (the additions to `log_op`).

| Function | Used for | Returns |
|---|---|---|
| J `static int inverse_op(int op)` | Returns the operation that undoes `op`: `pa`/`pb`, `ra`/`rra`, `rb`/`rrb`, `rr`/`rrr` pair up. `sa`, `sb`, `ss` undo themselves. | `int`: an `e_op` value. |
| J `static int fuse_ops(int previous, int current)` | Returns the single operation equal to two in a row: `sa`+`sb` gives `ss`, `ra`+`rb` gives `rr`, `rra`+`rrb` gives `rrr`. | `int`: an `e_op` value, or -1 if the pair does not fuse. |
| J `static void log_grow(t_ps *ps)` | Doubles the history buffer when it is full. | void. Calls `fatal_error` if the allocation fails. |

---

## 13. Chunk sort

Writes: `sort_chunk.c`.

| Function | Used for | Returns |
|---|---|---|
| P `int int_sqrt(int number)` | Integer square root, rounded down, used for the window size. | `int`: the floor of the square root. |
| P `static int nearest_in_window(t_stack *stack, int limit)` | Finds the cheapest index, from the top or from the bottom, of a value below `limit`. | `int`: the index to rotate to the top. |
| P `static void push_phase(t_ps *ps, int offset)` | Moves values from a to b. Only values below `pushed + offset` are eligible. If the moved value is among the smallest so far, it also rotates b so small values stay low. | void. |
| P `static int second_is_closer(t_ps *ps, int want)` | Checks whether the second largest value in b is cheaper to reach than the largest. | `int`: 1 if yes, 0 otherwise. |
| P `static void pull_phase(t_ps *ps)` | Brings the largest remaining value of b back to a. If `second_is_closer`, it takes the second largest first and then swaps. | void. |
| P `void sort_chunk(t_ps *ps)` | Runs the push phase with a window of about 1.5 times the square root of n, then the pull phase. | void. |

---

## 14. Quick sort on two stacks

Writes: `quick_move.c`, `quick_split.c`, `quick_easy.c`, `sort_quick.c`.

| Function | Used for | Returns |
|---|---|---|
| `static int is_a_location(int loc)` | Checks whether a location is on stack a. | `int`: 1 for `TOP_A` or `BOT_A`, 0 otherwise. |
| `static int is_top_location(int loc)` | Checks whether a location is a top. | `int`: 1 for `TOP_A` or `TOP_B`, 0 otherwise. |
| `int peek(t_ps *ps, int loc)` | Reads the next element of a chunk at `loc`, without moving it. | `int`: the value. |
| `void move_to(t_ps *ps, int from, int to)` | Moves one element from one location to another with few operations: a reverse rotation if it sits at a bottom, a push if the stacks differ, then a rotation if the target is not on top. | void. |
| `void set_chunk(t_chunk *chunk, int loc, int low, int size)` | Fills in a `t_chunk`. | void. |
| `static int destination_of(int loc, int kind)` | Decides where the smallest (0), middle (1) or largest (2) third of a chunk at `loc` should go. | `int`: an `e_loc` value. |
| `static void init_parts(t_chunk *chunk, t_chunk *parts)` | Computes the three thirds: their sizes, starting ranks and destinations. | void. |
| `void split_chunk(t_ps *ps, t_chunk *chunk, t_chunk *parts)` | Moves each element of the chunk to the destination of its third, judged by rank. | void. |
| `static void sort_top_three(t_ps *ps)` | Sorts the top three elements of a using `sa`, `pb`, `pa`. | void. |
| `void quick_small_chunk(t_ps *ps, t_chunk *chunk)` | Brings a chunk of at most 3 to the top of a, then sorts it. | void. |
| `static void quick_recursive(t_ps *ps, t_chunk chunk)` | Splits the chunk, then recurses on the largest third first, then middle, then smallest. Chunks of 3 or fewer go to `quick_small_chunk`. | void. |
| `void sort_quick(t_ps *ps)` | Starts with the whole stack a as one chunk at `TOP_A`. | void. |

---

## 15. LIS insertion (low disorder)

Writes: `lis.c`, `lis_plan.c`, `lis_run.c`, `sort_lis.c`.

| Function | Used for | Returns |
|---|---|---|
| `static int lower_bound(t_ps *ps, int *tail, int len, int value)` | Binary search in the patience-sorting tails array: the first position whose value is not less than `value`. | `int`: the position, from 0 to `len`. |
| `static int scan_lis(t_ps *ps, int *tail, int *prev)` | Patience sorting. For each element, records the length of the longest increasing run ending there, and a link to the previous element of that run. | `int`: the length of the LIS. |
| `int mark_lis(t_ps *ps, int *keep)` | Follows the links back from the end of the longest run and sets `keep[rank] = 1` for each element in it. | `int`: the LIS length, or -1 if the allocation fails. |
| `static void push_non_lis(t_ps *ps, int *keep, int to_push)` | Rotates a, pushing every element not marked in `keep` to b, until `to_push` have moved. | void. |
| `static int max_int(int first, int second)` | Returns the larger of two ints. | `int`: the larger value. |
| `int min_index(t_stack *stack)` | Finds the index of the smallest element. | `int`: the index, 0 for an empty-or-single stack. |
| `static int target_index(t_stack *stack, int min_pos, int value)` | In a (cyclically sorted from `min_pos`), finds where `value` should go: just before the first larger element. | `int`: the index in a. |
| `static void compute_plan(t_plan *plan, int a_size, int b_size)` | Costs the four alignments (`rr`, `rrr`, `ra`+`rrb`, `rra`+`rb`) and stores the cheapest in `plan`. | void. The result is in `plan->mode` and `plan->cost`. |
| `void find_best_plan(t_ps *ps, t_plan *best)` | Tries every element of b with `target_index` and `compute_plan`, and keeps the cheapest. | void. The result is in `best`. |
| `static void repeat_op(t_ps *ps, int op, int count)` | Performs `op` `count` times. | void. |
| `static void rotate_both(t_ps *ps, int a_steps, int b_steps, int reverse)` | Performs the shared rotation (`rr`, or `rrr` when `reverse` is set) while both counts are above 0, then the remaining single rotations. | void. |
| `void execute_plan(t_ps *ps, t_plan *plan)` | Performs the alignment in `plan`, then `pa` to push the element of b onto a. | void. |
| `static void insert_all(t_ps *ps)` | Repeats `find_best_plan` and `execute_plan` until b is empty. | void. |
| `void sort_lis(t_ps *ps)` | Marks the LIS, pushes the rest out, inserts them back, then rotates the minimum to the top. | void. Calls `fatal_error` if an allocation fails. |

---

## 16. Bench report

Writes: `bench.c`, `bench_names.c`, `utils.c`.

| Function | Used for | Returns |
|---|---|---|
| `static void put_disorder(t_ps *ps)` | Prints the disorder as a percentage with two decimals. | void. |
| `static void put_strategy(t_ps *ps)` | Prints the strategy name and its complexity class. | void. |
| `static void put_count(int op, long number, char *separator)` | Prints one `name: count` pair followed by a separator. | void. |
| `static void print_counts(long *counts)` | Prints the counter for every operation, in the layout the subject shows. | void. |
| `void print_bench(t_ps *ps)` | Counts operations in the history and prints the whole report to stderr. | void. |
| `char *cls_name(int mode)` | Strategy name for the report: Adaptive, Simple, Medium or Complex. | `char *`: a read-only string. |
| `char *big_o(int algo)` | Complexity class of the algorithm that ran. | `char *`: a read-only string. |
| `void put_str(int fd, const char *str)` | Writes a C string to a file descriptor. | void. |
| `void put_nbr(int fd, long number)` | Writes a number in decimal. We use this instead of `printf`. | void. |
| `int str_equal(const char *first, const char *second)` | Compares two C strings. | `int`: 1 if equal, 0 otherwise. |
| `void fatal_error(t_ps *ps)` | Prints `Error` on stderr, frees the state, exits with status 1. Used for memory failures. | void. Does not return, because it calls `exit`. |

---

## 17. Verify

Used throughout, not a single file.

| Tool | Used for |
|---|---|
| `test.py` | An independent simulator. It replays the printed operations on its own model of the stacks and checks that a ends sorted and b ends empty. It does not trust the C logic. |
| AddressSanitizer / UBSan | Catches memory errors and undefined behaviour at run time. |
| `norminette` | Checks the mechanical Norm rules. |
| Subject benchmark tiers | The operation-count targets for 100 and 500 numbers. |