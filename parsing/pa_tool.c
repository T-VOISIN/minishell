/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pa_tool.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/28 17:25:41 by niroched          #+#    #+#             */
/*   Updated: 2025/05/05 14:11:07 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

size_t	p_strlen(const char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (i);
	while (s[i])
		i++;
	return (i);
}

char	*p_strdup(const char *s)
{
	char	*str;
	size_t	size;
	size_t	i;

	size = 0;
	i = 0;
	if (!s)
		return (ft_strdup(""));
	while (s[size])
		size++;
	str = malloc (sizeof(char) * size + 1);
	if (!str)
		return (NULL);
	while (i < size)
	{
		str[i] = s[i];
		i++;
	}
	str[i] = '\0';
	return (str);
}

char	*p_strjoin(char *s1, char *s2)
{
	int		size;
	char	*temp;

	if (!s1 || !s2)
		return (NULL);
	size = p_strlen(s1) + p_strlen(s2) + 1;
	temp = malloc(size);
	if (!temp)
		return (NULL);
	size = 0;
	while (*s1)
	{
		temp[size] = *s1;
		s1++;
		size++;
	}
	while (*s2)
	{
		temp[size] = *s2;
		s2++;
		size++;
	}
	temp[size] = '\0';
	return (temp);
}

char	*free_strdup(char *s, int x)
{
	char	*str;
	size_t	size;
	size_t	i;

	size = 0;
	i = 0;
	while (s[size])
		size++;
	str = malloc (sizeof(char) * size + 1);
	if (!str)
		return (NULL);
	while (i < size)
	{
		str[i] = s[i];
		i++;
	}
	str[i] = '\0';
	if (x)
		free (s);
	return (str);
}

int	p_isalnum(char c)
{
	if (c <= 47)
		return (0);
	if (c <= 57)
		return (1);
	if (c <= 64)
		return (0);
	if (c <= 90)
		return (1);
	if (c == 95)
		return (1);
	if (c <= 96)
		return (0);
	if (c <= 122)
		return (1);
	return (0);
}
