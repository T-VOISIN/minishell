/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/06 17:14:49 by niroched          #+#    #+#             */
/*   Updated: 2025/02/24 18:42:03 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	size;
	char	*str;

	size = ft_strlen(s);
	if (start > size)
		return (ft_strdup(""));
	if (size - start < len)
		len = size - start;
	str = malloc (sizeof(char) * len + 1);
	if (!str)
		return (NULL);
	size = 0;
	while (size < len && s[start + size])
	{
		str[size] = s[start + size];
		size++;
	}
	str[size] = '\0';
	return (str);
}
