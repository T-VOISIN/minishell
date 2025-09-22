/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/11 14:00:03 by niroched          #+#    #+#             */
/*   Updated: 2025/02/25 13:21:02 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	i;
	size_t	size_s;
	size_t	size_d;

	size_s = ft_strlen(src);
	if (size < 1)
		return (size_s);
	size_d = ft_strlen(dst);
	i = 0;
	while (src[i] && size_d + i < size - 1)
	{
		dst[size_d + i] = src[i];
		i++;
	}
	dst[size_d + i] = '\0';
	if (size_d <= size)
		return (size_d + size_s);
	return (size + size_s);
}
