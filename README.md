*This project has been created as part of the 42 curriculum by aamadine.*

<div align="center">

# ft_printf

**A custom implementation of the standard C printf() function.**

</div>

---

## Table of Contents

- [Description](#description)
- [Instructions](#instructions)
  - [Compilation](#compilation)
  - [Usage](#usage)
- [Algorithm](#algorithm)
  - [Justification](#justification)
  - [Design choices](#design-choices)
- [Resources](#resources)

---

## Description

**`ft_printf`** is a 42 School project that recodes the standard C `printf()` function and packages it as a static library named `libftprintf.a`.

```c
int	ft_printf(const char *format, ...);
```

In C, printf() formats and writes output according to a format string and returns the number of characters printed (or a negative value on error).

Supported conversions and concepts:

| Conversion / Concept | Behavior & Role |
|---|---|
| **`%c`, `%s`, `%%`** | Writes a single character, a `char *` string (`(null)` if `NULL`), or a literal `%`. |
| **`%p`** | Writes a `void *` address in hexadecimal with a `0x` prefix (`(nil)` if `NULL`). |
| **`%d`, `%i`, `%u`** | Writes signed base-10 integers (including `-2147483648`) and unsigned base-10 integers. |
| **`%x`, `%X`** | Writes unsigned integers in lowercase (`0123456789abcdef`) or uppercase (`0123456789ABCDEF`) hexadecimal. |
| **Variadic arguments (`stdarg.h`)** | Accesses variable arguments via `va_start`, `va_arg`, and `va_end` and writes directly via `write()`. |

## Instructions

### Compilation

Build `libftprintf.a` from the repository root using `make`:

```bash
make
```

Additional `Makefile` rules:

```bash
make clean     # Remove object files (*.o)
make fclean    # Remove object files and libftprintf.a
make re        # Rebuild libftprintf.a from scratch
```

### Usage

Include `ft_printf.h` and link `libftprintf.a` when compiling a test program:

```c
#include "ft_printf.h"

int	main(void)
{
	int		printed;
	char	*str;

	str = "42";
	printed = ft_printf("Campus: %s | Hex: %x | Ptr: %p\n", str, 42, str);
	ft_printf("Bytes written: %d\n", printed);
	return (0);
}
```

Compile and link against `libftprintf.a`:

```bash
cc -Wall -Wextra -Werror main.c libftprintf.a -o test_print
```

## Algorithm

`ft_printf` walks the format string with a simple counter:

1. **Plain character:** if the current character is not `%`, it is written as-is with `write()`.
2. **Conversion:** if the current character is `%`, the next character is read and passed to a dispatcher (`ft_handle_specifier`), which calls the matching print function (`ft_print_char`, `ft_print_str`, `ft_print_p`, `ft_print_signed_decimal`, `ft_print_unsigned_decimal`, `ft_print_x` / `ft_print_x_uppercase`, or `ft_print_percent`) using `va_arg` to fetch the right argument type for that conversion.
3. **Error propagation:** every print function returns the number of bytes written, or `-1` if `write()` failed; `ft_printf` checks this after each step and stops early, returning `-1`, if any write fails or if the format string ends right after a `%`.
4. **Accumulation:** otherwise, each conversion's return value is added to a running total, which `ft_printf` returns once the whole format string has been consumed.

Numeric conversions are written digit by digit through recursion: `ft_print_unsigned_decimal`, `ft_printf_digits` (used internally for signed numbers) and `ft_print_hex_unit` all call themselves on `nbr / base` before printing `nbr % base`, so the most significant digit is written first without needing to build a temporary string.

### Justification

- **No buffering:** the subject explicitly forbids reimplementing `printf()`'s internal buffer, so every character is sent straight to `write(1, ...)`. This is simpler and keeps the function's behavior easy to reason about, at the cost of making more syscalls than the original.
- **Recursive digit printing:** dividing by the base before printing naturally reverses the digit order back to the correct one, avoiding an intermediate buffer and a separate reversal step.
- **One dispatcher function:** centralizing the `%` → conversion mapping in `ft_handle_specifier` keeps `ft_printf` itself short and focused only on walking the string and accumulating the total.

### Design choices

- **Single-argument retrieval per conversion:** each call to `ft_handle_specifier` retrieves at most one argument — the one required for the current conversion, if any — and returns immediately, with no need to look ahead or revisit prior arguments.
- **Edge cases handled explicitly:** `%s` with a `NULL` argument prints `(null)`, `%p` with a `NULL` argument prints `(nil)`, and `INT_MIN` (`-2147483648`) is special-cased in `ft_print_signed_decimal` since it cannot be negated without overflowing a signed `int`.
- **Separate uppercase/lowercase hex functions:** `ft_print_x` and `ft_print_x_uppercase` share the same recursive helper (`ft_print_hex_unit`) and differ only in the digit table passed to it, avoiding duplicated logic.

## Resources

- Relevant manual pages (`man`).
- The official 42 `ft_printf` subject.
- **Use of AI:** An AI assistant was used as a learning and review tool throughout this project. It was used to:
  - Explain how variadic functions and the `va_list` mechanism work.
  - Discuss edge cases (`NULL` strings/pointers, `INT_MIN`, write failures).
  - Help write and structure this `README.md`.