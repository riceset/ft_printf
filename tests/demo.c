#include "ft_printf.h"
#include <stdio.h>

int main(void)
{
    int count = ft_printf("Name: %s | Score: %d | Hex: %X\n", "Komeno", 42, 42u);
    ft_printf("Unsigned: %u | Negative: %i | Complete: 100%%\n", 42u, -42);
    ft_printf("First: %c | Second: %s | Third: %d\n", 'A', "Swift", 2026);
    printf("First line: %d bytes written\n", count);
    return 0;
}
