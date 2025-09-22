/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/24 16:30:57 by niroched          #+#    #+#             */
/*   Updated: 2025/02/24 16:44:03 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdarg.h>
#include <stdint.h>

static void	ft_d_putnbr(unsigned long n, char *set, unsigned long size, int *i)
{
	if (n >= size)
		ft_d_putnbr(n / size, set, size, i);
	write (1, &set[n % size], 1);
	*i = *i + 1;
}

static int	ft_pputx(char c, unsigned long n)
{
	int	i;

	i = 0;
	if (c == 'x')
		ft_d_putnbr((unsigned int) n, "0123456789abcdef", 16, &i);
	if (c == 'X')
		ft_d_putnbr((unsigned int) n, "0123456789ABCDEF", 16, &i);
	if (c == 'p')
	{
		write (1, "0x", 2);
		ft_d_putnbr(n, "0123456789abcedf", 16, &i);
		i = i + 2;
	}
	if (c == 'u')
		ft_d_putnbr((unsigned int) n, "0123456789", 10, &i);
	return (i);
}

int	ft_pprintf(char c, va_list *args)
{
	unsigned long	p;

	if (c == 'c')
		return (ft_putchar_fd((char)va_arg(*args, int), 1));
	if (c == 's')
		return (ft_putstr_fd(va_arg(*args, char *), 1));
	if (c == 'p')
	{
		p = va_arg(*args, uintptr_t);
		if (!p)
			return (write (1, "(nil)", 5));
		return (ft_pputx(c, (size_t) p));
	}
	if (c == 'x' || c == 'X')
		return (ft_pputx(c, va_arg(*args, size_t)));
	if (c == 'd' || c == 'i')
		return (ft_putnbr_fd(va_arg(*args, int), 1));
	if (c == 'u')
		return (ft_pputx(c, va_arg(*args, unsigned int)));
	if (c == '%')
		return (ft_putchar_fd('%', 1));
	return (-1);
}

int	ft_printf(const char *str, ...)
{
	size_t	i;
	size_t	len;
	va_list	args;
	int		pp;

	i = 0;
	len = 0;
	if (write(1, 0, 0) == -1 || !str)
		return (-1);
	va_start(args, str);
	while (str[i])
	{
		if (str[i] != '%')
			len = len + ft_putchar_fd(str[i], 1);
		else
		{
			pp = ft_pprintf(str[++i], &args);
			if (pp == -1)
				return (-1);
			len = len + pp;
		}
		i++;
	}
	va_end(args);
	return (len);
}
