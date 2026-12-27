<h1 align="center">ft_printf</h1>

<p align="center"><b><i>A compact reimplementation of printf in C using variadic arguments.</i></b></p>

<p align="center"><img src="docs/assets/printf-tests.png" alt="Six passing regression cases and working variadic-format example" width="760"></p>

*Actual regression output and multi-argument demonstration from [the ARM64 fix](https://github.com/riceset/ft_printf/pull/1). These fixes are in the open PR, not yet merged.*


## Build

```sh
git clone https://github.com/riceset/ft_printf.git
cd ft_printf
make
```

The Makefile produces the static library `libftprintf.a`.

## Example

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("string: %s\n", "Hello, 42!");
    ft_printf("signed: %d\n", -42);
    ft_printf("unsigned: %u\n", 42u);
    ft_printf("hex: %x\n", 42u);
    ft_printf("HEX: %X\n", 42u);
    ft_printf("progress: 100%%\n");
    return 0;
}
```

Save as `demo.c`, then run:

```sh
cc -Wall -Wextra -Werror -I includes demo.c libftprintf.a -o demo
./demo
```

Actual output (Apple Silicon macOS):

```text
string: Hello, 42!
signed: -42
unsigned: 42
hex: 2a
HEX: 2A
progress: 100%
```

> [!IMPORTANT]
> This historical implementation passes `va_list` by value to its formatter. Testing on ARM64 revealed incorrect results when a format string contains multiple argument-consuming conversions. The example uses one conversion per call. The original implementation has not been modified.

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

This is the subset implemented for the 42 project, not a full replacement for the C standard library's formatting rules.
