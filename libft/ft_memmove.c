/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/05 11:56:00 by niroched          #+#    #+#             */
/*   Updated: 2025/02/24 17:28:11 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	ft_strncpy(char *dest, char *src, int n)
{
	int	i;

	i = 0;
	if (n <= 0 || src == dest)
		return ;
	if (dest < src)
	{
		while (i < n)
		{
			dest[i] = src[i];
			i++;
		}
	}
	else
	{
		n--;
		while (n >= 0)
		{
			dest[n] = src[n];
			n--;
		}
	}
}

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	char	*str_d;
	char	*str_s;

	str_d = (char *) dest;
	str_s = (char *) src;
	ft_strncpy(str_d, str_s, n);
	return (dest);
}
