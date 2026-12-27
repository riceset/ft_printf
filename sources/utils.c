/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkomeno <tkomeno@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/04/30 05:05:21 by tkomeno           #+#    #+#             */
/*   Updated: 2022/05/05 09:18:01 by tkomeno          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include <errno.h>

static int	write_all(const char *text, size_t size)
{
	size_t	done;
	ssize_t	written;

	if (size > INT_MAX)
		return (-1);
	done = 0;
	while (done < size)
	{
		written = write(STDOUT_FILENO, text + done, size - done);
		if (written < 0 && errno == EINTR)
			continue ;
		if (written <= 0)
			return (-1);
		done += (size_t)written;
	}
	return ((int)done);
}

int	ft_putchar(char c)
{
	return (write_all(&c, 1));
}

int	ft_putstr(char *str)
{
	size_t	len;

	if (!str)
		str = "(null)";
	len = 0;
	while (str[len])
		len++;
	return (write_all(str, len));
}

int	ft_putaddress(unsigned long long nbr, char *base)
{
	unsigned long long	digits;
	int					len;

	digits = 0;
	while (base[digits])
		digits++;
	if (digits < 2)
		return (-1);
	len = 0;
	if (nbr >= digits)
		len = ft_putaddress(nbr / digits, base);
	if (len < 0 || ft_putchar(base[nbr % digits]) < 0)
		return (-1);
	return (len + 1);
}

int	ft_putnbr(long long nbr, char *base)
{
	int						len;
	unsigned long long	magnitude;

	if (nbr >= 0)
		return (ft_putaddress((unsigned long long)nbr, base));
	if (ft_putchar('-') < 0)
		return (-1);
	magnitude = 0ULL - (unsigned long long)nbr;
	len = ft_putaddress(magnitude, base);
	if (len < 0)
		return (-1);
	return (len + 1);
}
