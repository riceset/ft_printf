<h1 align="center">ft_printf</h1>

<p align="center"><b><i>A compact implementation of printf in C for the 42 curriculum.</i></b></p>

## Demonstration

![Actual regression test and demo output on Apple Silicon](docs/assets/printf-tests.png)

*Actual terminal output from `make -s test demo`, rendered as a PNG.*

## Build and use

```sh
git clone https://github.com/riceset/ft_printf.git
cd ft_printf
make
make demo
make test
```

The Makefile produces the static library `libftprintf.a`. To link it in a program, include `ft_printf.h` and pass the archive to your compiler:

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Name: %s | Score: %d | Hex: %X\n", "Komeno", 42, 42u);
    ft_printf("Unsigned: %u | Negative: %i | Complete: 100%%\n", 42u, -42);
    return 0;
}
```

```sh
cc -Wall -Wextra -Werror -I includes example.c libftprintf.a -o example
./example
```

The complete demonstration is in [tests/demo.c](tests/demo.c).

## Corrections

The original formatter passed its variadic argument list by value. On ARM64, consuming an argument in a helper did not advance the caller's list, so mixed conversions could read the wrong argument or crash.

The revised parser passes the address of the same argument list to every conversion and uses `va_arg(*ap, ...)` inside the helper. See [ft_printf.c](sources/ft_printf.c).

Other fixes:

- Read pointer arguments as `void *` and convert to `uintptr_t` before formatting.
- Preserve the full unsigned range and avoid signed overflow for the smallest negative value.
- Handle partial writes and interrupted writes; return `-1` on a write error or unsupported/incomplete format.
- Handle null strings as `(null)` and null pointers as `0x0` (this project's convention).

## Supported conversions

| Specifier | Value |
| --- | --- |
| `%c` | Character |
| `%s` | String |
| `%p` | Pointer address |
| `%d`, `%i` | Signed decimal integer |
| `%u` | Unsigned decimal integer |
| `%x`, `%X` | Hexadecimal integer |
| `%%` | Literal percent sign |

## Verification

`make test` runs six regression cases, including mixed conversions compared with the system formatter, integer boundaries, pointers, null arguments, embedded NUL bytes, invalid formats and write errors.

All six cases and the demo passed on Apple Silicon macOS, including a build with AddressSanitizer and UndefinedBehaviorSanitizer. This library implements the required conversion subset, not the complete C standard library formatting syntax (flags, width, precision or floating-point conversions).
