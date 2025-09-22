/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/07 14:06:29 by niroched          #+#    #+#             */
/*   Updated: 2025/02/27 11:32:48 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_ischarset(const char *str, char c)
{
	size_t	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			return (1);
		i++;
	}
	return (0);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	start;
	size_t	size;

	start = 0;
	size = 0;
	while (ft_ischarset(set, s1[start]))
		start++;
	size = ft_strlen(s1);
	if (size == 0)
		return (ft_strdup(""));
	while (ft_ischarset(set, s1[size - 1]))
		size--;
	return (ft_substr(s1, start, size - start));
}
