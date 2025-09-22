/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/10 10:31:39 by niroched          #+#    #+#             */
/*   Updated: 2025/02/24 16:25:25 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	ft_n_putnbr(int n, char *str, size_t *i)
{
	if (n >= 10)
		ft_n_putnbr(n / 10, str, i);
	str[*i] = n % 10 + '0';
	*i = *i + 1;
}

int	ft_putnbr_fd(int n, int fd)
{
	char	str[13];
	size_t	i;

	i = 0;
	if (n < 0)
	{
		str[i] = '-';
		i++;
		if (n == -2147483648)
		{
			n = n + 2000000000;
			str[1] = '2';
			i++;
		}
		n = -n;
	}
	ft_n_putnbr(n, str, &i);
	str[i] = '\0';
	if (write (fd, str, i) == -1)
		return (-1);
	return (i);
}
