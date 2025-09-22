/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/10 10:26:17 by niroched          #+#    #+#             */
/*   Updated: 2025/04/08 09:35:18 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_putstr_fd(char *s, int fd)
{
	size_t	i;

	i = 0;
	if (!s)
		return (write(fd, "(null)", 6));
	while (s[i])
		i++;
	if (write(fd, s, i) == -1)
		return (-1);
	return (i);
}

void	ft_strnbr(char *str, int a, int fd, int endl)
{
	char	*print_str;
	char	*print_nbr;

	print_nbr = ft_itoa(a);
	if (!print_nbr)
		return ;
	print_str = ft_strjoin(str, print_nbr);
	if (!print_str)
		return ;
	ft_putstr_fd(print_str, fd);
	free(print_str);
	free(print_nbr);
	while (endl)
	{
		write(fd, "\n", 1);
		endl--;
	}
}

void	ft_putstr2(int a, char *str, ...)
{
	va_list	args;
	char	*temp;

	va_start(args, str);
	while (a--)
	{
		temp = (char *) va_arg(args, unsigned long);
		ft_putstr_fd(temp, 1);
	}
	va_end(args);
}

void	ft_put_tab(char **ta)
{
	while (ta++)
	{
		ft_putstr_fd(*ta, 1);
		write (1, "\n", 1);
	}
}
