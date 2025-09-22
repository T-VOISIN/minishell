/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 11:22:52 by niroched          #+#    #+#             */
/*   Updated: 2025/02/24 16:18:43 by niroched         ###   ########lyon.fr   */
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

static int	ft_nsize(int n)
{
	int	s;

	s = 0;
	if (n <= 0)
		s++;
	while (n != 0)
	{
		n = n / 10;
		s++;
	}
	return (s + 1);
}

char	*ft_itoa(int n)
{
	char	*str;
	size_t	i;

	i = 0;
	str = malloc(sizeof(char) * ft_nsize(n));
	if (!str)
		return (0);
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
	return (str);
}
