*This project has been created as part of the 42 curriculum by pakiki.*

# 📄 get_next_line

## 📝 Description

**get_next_line** is a core C programming project in the **42 Beirut** curriculum focused on file descriptor I/O, dynamic memory management, and persistent state via `static` variables.

### 🎯 Project Goal
The goal of the project is to implement a function with the prototype:

```c
char	*get_next_line(int fd);
```

When called repeatedly in a loop, `get_next_line()` reads and returns one line at a time from the given file descriptor `fd`, including the terminating newline character (`\n`) when present, until end-of-file (EOF) is reached or an error occurs (returning `NULL`).

### 🗂️ Repository Overview
* **Mandatory part:** Manages reading from a single file descriptor using **one `static` pointer** (`static char *buf`).
  * `get_next_line.h` — Header file defining prototypes and default `BUFFER_SIZE`.
  * `get_next_line.c` — Core reading loop, line extraction, and static state management.
  * `get_next_line_utils.c` — Helper utilities (`ft_strlen`, `ft_strchr`, `ft_strjoin`, `dup_from_index`, `trim_buf`).
* **Bonus part:** Manages multiple file descriptors simultaneously without losing each descriptor's reading state, using **one `static` pointer array** (`static char *buf[OPEN_MAX]`).
  * `get_next_line_bonus.h` — Bonus header with `OPEN_MAX` support and function prototypes.
  * `get_next_line_bonus.c` — Multi-fd `get_next_line()` implementation.
  * `get_next_line_utils_bonus.c` — Helper utilities for the bonus implementation.

---

## ⚙️ Instructions

### 🔧 Compilation
Per the 42 `get_next_line` subject, no `Makefile` is submitted. Compile the source files directly alongside your test `main.c` using `cc` with the required flags (`-Wall -Wextra -Werror`) and an optional `-D BUFFER_SIZE=<n>` flag:

* **Mandatory:**
  ```bash
  cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
  ```

* **Bonus (multiple file descriptors):**
  ```bash
  cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main_bonus.c -o gnl_bonus
  ```

* **Default `BUFFER_SIZE`:**
  ```bash
  cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -o gnl
  ```
  *(Falls back to `#define BUFFER_SIZE 42` in the header when `-D BUFFER_SIZE` is omitted.)*

### ▶️ Execution & Usage Example
Create a small test program (`main.c`) that opens a file (or reads from `stdin` on `fd = 0`) and loops until `get_next_line()` returns `NULL`:

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("example.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```

Run the compiled binary (and verify zero memory leaks with Valgrind):

```bash
./gnl
valgrind --leak-check=full --show-leak-kinds=all ./gnl
```

---

## 🧠 Algorithm Explanation & Justification

### 🔄 How the Selected Algorithm Works
The implementation uses a **persistent dynamic accumulator buffer** (`static char *buf` in mandatory, `static char *buf[OPEN_MAX]` in bonus) structured into four distinct phases per `get_next_line(fd)` call:

1. **Input Validation:**
   Immediately returns `NULL` if `fd < 0` (or `fd >= OPEN_MAX` in bonus) or `BUFFER_SIZE <= 0`, avoiding invalid memory indexing or zero-byte reads.
2. **Chunked Reading & Accumulation (`read_until_nextline`):**
   * Allocates a temporary read buffer `res` of size `(size_t)BUFFER_SIZE + 1`.
   * Repeatedly calls `read(fd, res, BUFFER_SIZE)` until `ft_strchr(res, '\n')` detects a newline or `read()` returns `0` (EOF).
   * Null-terminates `res` and appends it to the persistent `buf` via `ft_strjoin(buf, res)`, which frees the previous `buf` pointer on every concatenation so no intermediate allocations leak.
   * If `read()` returns `-1` or `malloc()` fails at any point, both `buf` and `res` are immediately freed and `NULL` is returned.
3. **Line Extraction (`check_line` & `get_line_len`):**
   * Computes the exact length up to and including `\n` (or up to `\0` if EOF was reached without a trailing newline).
   * Allocates `len + 1` bytes and copies the line into a standalone string returned to the caller.
4. **Leftover Preservation (`trim_buf` & `dup_from_index`):**
   * Advances past the `\n` in `buf`. If unread characters remain after `\n`, duplicates that suffix into a new `buf` and frees the old one; if no characters remain (or there was no `\n` at EOF), frees `buf` and sets it to `NULL`.

### ✅ Justification for This Design
* **Strict Compliance with the Single-Static-Variable Constraint:** Storing only the unread remainder in a single `static char *buf` (or `static char *buf[OPEN_MAX]` for bonus) keeps state management minimal, self-contained, and compliant with 42 Norminette rules (function length, variable count, and formatting).
* **Deterministic Ownership & Zero Memory Leaks:** Every heap pointer has a single clear owner at every step—`ft_strjoin` and `dup_from_index` consume and free the old `buf`, `read_until_nextline` frees its temporary chunk `res` on all exit paths, and the caller owns only the returned `line`.
* **Predictable Behavior Across Extreme `BUFFER_SIZE` Values:** Because accumulation stops as soon as `res` contains `\n` and leftover bytes stay in `buf`, the same logic handles `BUFFER_SIZE = 1`, arbitrary sizes like `BUFFER_SIZE = 42`, and huge buffers like `BUFFER_SIZE = 10000000` without losing bytes between calls.
* **Clean Multi-FD Scaling (Bonus):** Indexing the single static array directly by `fd` (`buf[fd]`) gives $O(1)$ lookup per file descriptor with zero linked-list node overhead, allowing interleaved reads across `fd`s `3`, `4`, `5`, etc., while reusing the exact same helper functions.

---

## 📚 Resources

### 📖 Classic References & Documentation
* **Linux Programmer's Manual (`man` pages):**
  * `man 2 read` — File descriptor reading semantics, return values, and error handling.
  * `man 2 open` / `man 2 close` — File descriptor lifecycle management.
  * `man 3 malloc` / `man 3 free` — Dynamic heap memory allocation and deallocation.
* **C Language & Static Storage Duration:**
  * *The C Programming Language (2nd Edition)* by Brian W. Kernighan and Dennis M. Ritchie — Section on static variables, pointers, and I/O.
  * [cppreference — Storage-class specifiers (`static`)](https://en.cppreference.com/w/c/language/storage_duration)
* **42 Curriculum & Testing Tools:**
  * 42 `get_next_line` Subject PDF & 42 Norm v3 documentation.
  * [Tripouille / gnlTester](https://github.com/Tripouille/gnlTester) — Automated edge-case and Valgrind test suite for `get_next_line`.

### 🤖 Use of AI
AI assistance was used responsibly during this project for the following specific tasks:
* **Debugging & Edge-Case Analysis:** Helping diagnose memory-management edge cases (ensuring `buf` is reset to `NULL` after freeing on `read()` error) and understanding Valgrind instrumentation overhead on `BUFFER_SIZE = 1` with large single-line files.
* **Test Harness Creation:** Generating standalone `main.c` and `main_bonus.c` test drivers to verify interleaved multi-descriptor reading and leak-free execution under Valgrind.
* **Documentation:** Structuring and formatting this `README.md` to meet all 42 curriculum requirements.
