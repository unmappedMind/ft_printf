*This project has been created as part of the 42 curriculum by hhorra.*

# ft_printf

## Description

`ft_printf` is a recode of the C library function `printf`. The goal of the
project is to learn how variadic functions work (`stdarg.h`) and to build a
small static library, `libftprintf.a`, that can be reused in other projects.

Supported conversions: `%c` `%s` `%p` `%d` `%i` `%u` `%x` `%X` `%%`.

The function returns the number of characters written, or `-1` on error.

How it works:

- `ft_printf` starts the `va_list` and calls `ft_parse`.
- `ft_parse` reads the format string one character at a time. A normal
  character is written directly. A `%` followed by a valid conversion is sent
  to `ft_dispatch`, which reads the matching argument with `va_arg` and calls
  the right helper (`ft_putnbr`, `ft_puthex`, `ft_putstr`, ...).
- Every helper returns the number of characters written, or `-1` if `write`
  fails. The total is added up and returned.

Behavior notes (same as `printf` from glibc on Linux):

- A `%` at the very end of the format returns `-1`.
- `%s` with `NULL` prints `(null)`, and `%p` with `NULL` prints `(nil)`.
- An unknown conversion such as `%k` is printed as it is.

Files: `ft_printf.c`, `ft_helper.c`, `ft_helper2.c`, `ft_printf.h`, `Makefile`.

## Algorithm

**Algorithm: one linear pass over the format string.**
`ft_parse` walks through the format with an index `i`, from the first
character to the `'\0'`. At each step there are three cases:

1. A `%` that is the last character: the format is incomplete, so the
   function stops and returns `-1` (like glibc).
2. A `%` followed by a valid conversion character: the conversion is sent to
   `ft_dispatch` and the index moves forward by 2.
3. Anything else: the character is written as it is and the index moves
   forward by 1.

**Dispatch: a chain of `if` on the conversion character.**
`ft_dispatch` reads the right argument with `va_arg` and calls the right
helper. With only 9 conversions this is the simplest and most readable
choice.

**Number printing: recursion.**
`ft_putbase` prints a number in any base: it calls itself with `n / base`
to print the higher digits first, then prints the last digit with
`digits[n % base]`. It is used for `%d`, `%i`, `%u`, `%x`, `%X` and `%p` with
the base and the digit string as parameters, so the code is written only
once.

**Return value and errors.**
Every helper returns the number of characters it wrote, or `-1` if `write`
fails. `ft_parse` adds these values up and stops at the first `-1`, which is
returned to the caller.

## Instructions

Build the library:

```
make
```

Other rules: `make clean`, `make fclean`, `make re`.

Use it in your own code:

```c
#include "ft_printf.h"

int	main(void)
{
	ft_printf("Hello %s, you are %d years old\n", "42", 8);
	return (0);
}
```

```
cc -Wall -Wextra -Werror main.c libftprintf.a -o test
```

## Resources

- `man 3 printf`, `man 3 stdarg`, `man 2 write`
- System V AMD64 ABI documentation (how arguments are passed to variadic
  functions on x86-64)

AI usage: I used an AI assistant (Claude) for the following tasks:

- Code review of `ft_printf.c`, `ft_helper.c` and `ft_helper2.c` before the
  evaluation (checking the behavior against the real `printf`).
- Explanations of how variadic functions work (`va_list`, registers,
  default argument promotion) and of the behavior of `printf` for a `%` at
  the end of the format.
- Suggestions of test cases to compare my output and return values with the
  real `printf`.
- Help to write this README (structure and wording).

