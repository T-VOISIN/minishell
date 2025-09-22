/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   new_split.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 11:47:12 by tvoisin           #+#    #+#             */
/*   Updated: 2025/04/08 17:13:24 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	*ft_freesplit(char **dest, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len)
	{
		free(dest[i]);
		i++;
	}
	free(dest);
	return (NULL);
}

static char	*ft_strndup(const char *str, size_t size)
{
	char	*mtr;
	size_t	i;

	mtr = malloc(sizeof(char) * (size + 1));
	if (!mtr)
		return (NULL);
	i = 0;
	while (i < size)
	{
		mtr[i] = str[i];
		i++;
	}
	mtr[size] = '\0';
	return (mtr);
}

static size_t	count_words(const char *s, char c)
{
	size_t	i;
	size_t	count;

	i = 0;
	count = 0;
	if (!s)
		return (0);
	if (s[0] != c)
		count++;
	while (s[i])
	{
		if (s[i] == c)
		{
			count++;
			i++;
		}
		while (s[i] && s[i] != c)
			i++;
	}
	if (i >= 1 && s[i - 1] == c)
		count++;
	return (count);
}

char	**start_c(char c, int start, char *s, char **tab)
{
	int	end;
	int	x;

	x = size_env(tab);
	end = 0;
	while (s[start])
	{
		if (s[start] == c)
		{
			end = start + 1;
			while (s[end] && s[end] != c)
				end++;
			tab[x++] = ft_strndup(s + start, end - start);
			if (!tab[x - 1])
				return (ft_freesplit(tab, x));
			start = end;
		}
		else
			start++;
	}
	tab[x] = NULL;
	return (tab);
}

char	**ft_new_split(char *s, char c)
{
	char	**tab;
	size_t	start;
	int		x;

	x = 0;
	start = 0;
	if (!s)
		return (NULL);
	tab = ft_calloc(sizeof(char *), (count_words(s, c) + 1));
	if (!tab)
		return (NULL);
	if (s[0] != c)
	{
		while (s[start] && s[start] != c)
			start++;
		tab[x++] = ft_strndup(s, start);
		if (!tab[x - 1])
			return (ft_freesplit(tab, x));
	}
	tab = start_c(c, start, s, tab);
	return (tab);
}
