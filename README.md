<h1 align="center">ft_printf</h1>

<p align="center"><b><i>A compact reimplementation of printf in C using variadic arguments.</i></b></p>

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
    ft_printf("Hello %s! %d\n", "world", 42);
    return (0);
}
```

```sh
cc main.c libftprintf.a -I includes -o main
./main
```

Expected output:

```text
Hello world! 42
```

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
