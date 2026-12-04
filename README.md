*This activity has been created as part of the 42 curriculum by urastell.*

# ft_printf

## Description

`ft_printf` is a recreation of the `printf()` function from the C standard library.

```c
int ft_printf(const char *format, ...);
```

It writes `format` to the standard output, replacing each conversion (`%` followed by a letter) with the next argument, and returns the number of characters printed (or `-1` if an error occurs).

The goal of the project is to learn how to:
- write a **variadic function** (a function that accepts a variable number of arguments) with `va_start`, `va_arg` and `va_end`,
- convert numbers to text in different bases (decimal, hexadecimal),
- build a static library with a `Makefile` and reuse the Libft inside it.

### Supported conversions

| Conversion | Prints | Example |
|---|---|---|
| `%c` | a single character | `ft_printf("%c", 'A')` → `A` |
| `%s` | a string (`(null)` if the pointer is `NULL`) | `ft_printf("%s", "hi")` → `hi` |
| `%p` | a pointer address in hexadecimal (`(nil)` if `NULL`) | `0x7ffc85f936b8` |
| `%d` / `%i` | a signed decimal integer | `-2147483648` |
| `%u` | an unsigned decimal integer | `4294967295` |
| `%x` | an unsigned number in lowercase hexadecimal | `ff` |
| `%X` | an unsigned number in uppercase hexadecimal | `FF` |
| `%%` | a percent sign | `%` |

## Instructions

### Compilation

```bash
make
```

This first builds the Libft (in the `libft/` folder) with its own Makefile, then creates the library **`libftprintf.a`** at the root of the repository.

| Rule | Effect |
|---|---|
| `make` / `make all` | Builds `libft.a`, then `libftprintf.a` |
| `make clean` | Removes the object files (`.o`) |
| `make fclean` | Removes the object files and both libraries |
| `make re` | Runs `fclean`, then `all` |

### Usage example

```c
#include "ft_printf.h"

int	main(void)
{
	int	len;

	len = ft_printf("Hello %s, you are %d years old\n", "Ugo", 22);
	ft_printf("%d characters printed\n", len);
	return (0);
}
```

```bash
cc -Wall -Wextra -Werror main.c -I. -Ilibft libftprintf.a -o test
./test
```

### Files

| File | Content |
|---|---|
| `ft_printf.c` | `ft_printf()`: reads the format string and dispatches each conversion |
| `printf_utils.c` | Output functions: characters, strings, numbers and pointers |
| `ft_printf.h` | Prototypes and includes |
| `libft/` | The Libft sources and their Makefile |
| `Makefile` | Builds `libft.a`, then `libftprintf.a` |

## Algorithm and design choices

### Reading the format string

`ft_printf` goes through `format` one character at a time:

1. If the character is **not** a `%`, it is printed as is.
2. If it is a `%`, the next character is the **conversion letter**: `ft_dispatch` reads it, takes the next argument with `va_arg`, and calls the right output function.
3. Every output function returns the number of characters it printed. `ft_printf` adds these values to a counter, which becomes its return value.
4. If a write fails (`-1`), `ft_printf` stops immediately, calls `va_end` and returns `-1`.

### Variadic arguments

`ft_printf` does not know in advance how many arguments it receives, nor their types. The conversion letters in `format` give this information:
- `va_start(ap, format)` starts reading the arguments that follow `format`,
- `va_arg(ap, type)` returns the next argument, read with the given type,
- `va_end(ap)` ends the reading.

The type given to `va_arg` must match the type of the argument that was passed after **default argument promotion**: a `char` is promoted to `int`, so `%c` reads an `int` and then converts it to `char`.

`ft_dispatch` receives a **pointer** to the `va_list` (`va_list *ap`). If a `va_list` is passed by value to another function that calls `va_arg` on it, the C standard says that the original `va_list` becomes indeterminate in the caller. Passing a pointer guarantees that each `va_arg` call moves forward in the same list.

### Printing numbers: one function for every base

`ft_putnbr_base(n, base)` prints an unsigned number in any base, given as a string of digits:
- `"0123456789"` for `%u`,
- `"0123456789abcdef"` for `%x` and `%p`,
- `"0123456789ABCDEF"` for `%X`.

It is **recursive**: if `n` has more than one digit, it first prints `n / base_length` (the highest digits), then the last digit `base[n % base_length]`. This way, the digits come out in the right order without a temporary buffer or a reversed string.

It takes an `unsigned long` so that it can also print **pointers**, which are 64 bits wide on a 64-bit system (an `unsigned int` is only 32 bits).

### Signed numbers (`%d`, `%i`)

Signed integers are converted with `ft_itoa` from the Libft, then printed as a string. `ft_itoa` already handles the minus sign and the special case of `INT_MIN` (`-2147483648`), whose opposite cannot be stored in an `int`.

### Special cases

- `%s` with a `NULL` pointer prints `(null)`, and `%p` with a `NULL` pointer prints `(nil)`, like the original `printf` on Linux.
- `%c` with `'\0'` writes that character and counts it (return value `1`), like the original `printf`.
- There is **no output buffer**: each character or string is written directly with `write()`, as required by the subject.
- Unknown conversions print nothing.

### Why this design

- **Simple to extend**: adding a conversion only requires one new `else if` in `ft_dispatch` and, if needed, one output function.
- **Little duplicated code**: `%u`, `%x`, `%X` and `%p` share the same number printing function, only the base changes.
- **No memory allocation** for unsigned numbers and pointers, so no possible leak. The only allocation is in `ft_itoa` (for `%d` / `%i`), and it is freed right after printing.

## Resources

- `man 3 printf`: the behavior and return value of the original function
- `man 3 stdarg`: `va_start`, `va_arg`, `va_end`, with an example of a variadic function
- `man 2 write`
- 42 subject: *ft_printf*

### Use of AI

Claude was used to write this README from my code, which I then reviewed.