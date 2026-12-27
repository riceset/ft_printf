/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkomeno <tkomeno@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/04/29 08:25:25 by tkomeno           #+#    #+#             */
/*   Updated: 2022/05/01 07:43:25 by tkomeno          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include <stdint.h>

static int	put_pointer(void *ptr)
{
	int	prefix;
	int	digits;

	prefix = ft_putstr("0x");
	if (prefix < 0)
		return (-1);
	digits = ft_putaddress((uintptr_t)ptr, "0123456789abcdef");
	if (digits < 0)
		return (-1);
	return (prefix + digits);
}

static int	put_fmt(va_list *ap, char fmt)
{
	if (fmt == '%')
		return (ft_putchar('%'));
	if (fmt == 'd' || fmt == 'i')
		return (ft_putnbr(va_arg(*ap, int), "0123456789"));
	if (fmt == 'u')
		return (ft_putnbr(va_arg(*ap, unsigned int), "0123456789"));
	if (fmt == 'x')
		return (ft_putnbr(va_arg(*ap, unsigned int), "0123456789abcdef"));
	if (fmt == 'X')
		return (ft_putnbr(va_arg(*ap, unsigned int), "0123456789ABCDEF"));
	if (fmt == 'c')
		return (ft_putchar(va_arg(*ap, int)));
	if (fmt == 'p')
		return (put_pointer(va_arg(*ap, void *)));
	if (fmt == 's')
		return (ft_putstr(va_arg(*ap, char *)));
	return (-1);
}

int	ft_printf(const char *fmt, ...)
{
	va_list	ap;
	int		len;
	int		written;

	if (!fmt)
		return (-1);
	va_start(ap, fmt);
	len = 0;
	while (*fmt)
	{
		if (*fmt == '%')
			written = put_fmt(&ap, *++fmt);
		else
			written = ft_putchar(*fmt);
		if (written < 0 || written > INT_MAX - len)
		{
			len = -1;
			break ;
		}
		len += written;
		fmt++;
	}
	va_end(ap);
	return (len);
}
