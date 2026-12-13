*This project has been created as part of the 42 curriculum by pakiki.*

# 📚 Libft

> My very first own C library a foundational toolkit built from scratch for the 42 common core.

---

## 📖 Description

**Libft** is the first project in the 42 common core. The goal is to build a foundational C library (`libft.a`) from scratch by re-coding standard functions from the C standard library (`libc`), along with additional utility and linked-list manipulation functions. Because standard library functions are restricted in many future 42 projects, this library serves as a reusable toolkit throughout the cursus.

### 🛡️ Project Rules & Constraints
* Written strictly in C following the **42 Norm (Norminette)**.
* No global variables are allowed.
* All heap-allocated memory is properly freed with **zero memory leaks**.

---

## ⚙️ Instructions

### 🛠️ Compilation

The project includes a `Makefile` that compiles the source files with `-Wall -Wextra -Werror` and archives them into `libft.a` using `ar`. Go to your terminal, make sure you are inside the project directory, and run any of the following commands:

| Command | Action |
| :--- | :--- |
| `make` | Compile the library (`libft.a`) |
| `make clean` | Remove object files (`.o`) |
| `make fclean` | Remove object files (`.o`) and `libft.a` |
| `make re` | Recompile the entire project from scratch |

### 🚀 Usage

To use `libft` in another C project, include the header file in your source code:

```c
#include "libft.h"
```

Then, go to your terminal and link the compiled archive during compilation:

```bash
cc -Wall -Wextra -Werror main.c -L. -lft
```

---

## 🧩 Library Overview

### Part 1: Libc Functions
Re-implementations of standard C functions prefixed with `ft_`:

* **Character checks & conversions:**
  `ft_isalpha` • `ft_isdigit` • `ft_isalnum` • `ft_isascii` • `ft_isprint` • `ft_toupper` • `ft_tolower`
* **String manipulation:**
  `ft_strlen` • `ft_strlcpy` • `ft_strlcat` • `ft_strchr` • `ft_strrchr` • `ft_strncmp` • `ft_strnstr` • `ft_strdup`
* **Memory manipulation:**
  `ft_memset` • `ft_bzero` • `ft_memcpy` • `ft_memmove` • `ft_memchr` • `ft_memcmp` • `ft_calloc`
* **Conversion:**
  `ft_atoi`

### Part 2: Additional Functions
Utility functions not included in `libc` (or present in different forms):

* **String processing:**
  `ft_substr` • `ft_strjoin` • `ft_strtrim` • `ft_split` • `ft_strmapi` • `ft_striteri`
* **Conversion:**
  `ft_itoa`
* **File descriptor output:**
  `ft_putchar_fd` • `ft_putstr_fd` • `ft_putendl_fd` • `ft_putnbr_fd`

### Part 3: Linked List Functions
Functions to create and manipulate singly linked lists using the `t_list` structure:

* **Creation & insertion:**
  `ft_lstnew` • `ft_lstadd_front` • `ft_lstadd_back`
* **Traversal & inspection:**
  `ft_lstsize` • `ft_lstlast` • `ft_lstiter` • `ft_lstmap`
* **Deletion:**
  `ft_lstdelone` • `ft_lstclear`

---

## 📚 Resources

* **Documentation:** Official Documentation / Man Pages (`man 3 <function>`).
* **References:** Relevant articles, videos, or peer resources used to understand the concepts.
* **AI Usage:** Used for explaining how some concepts work, debugging edge cases, and structuring this README.
