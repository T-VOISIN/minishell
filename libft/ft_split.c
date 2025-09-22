/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/07 15:45:52 by niroched          #+#    #+#             */
/*   Updated: 2025/02/27 14:26:27 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	*ft_strndup(char *mtr, char *str, char c)
{
	size_t	i;
	size_t	size;

	i = 0;
	size = 0;
	while (str[size] != c && str[size] != '\0')
		size++;
	mtr = malloc (sizeof(char) * size + 1);
	if (!mtr)
		return (0);
	i = 0;
	while (i <= size)
	{
		mtr[i] = str[i];
		i++;
	}
	mtr[size] = '\0';
	return (mtr);
}

static size_t	deftab(char const *s, char c)
{
	size_t	i;
	size_t	j;
	size_t	count;

	i = 0;
	count = 0;
	while (s[i])
	{
		while (s[i] && s[i] == c)
			i++;
		j = 0;
		while (s[i + j] && s[i + j] != c)
			j++;
		if (j != 0)
			count++;
		i = i + j;
	}
	return (count);
}

int	ft_tab_free(char **ta, int x)
{
	if (ta[x] != 0)
		return (0);
	while (x >= 0)
	{
		free(ta[x]);
		x--;
	}
	free (ta);
	return (1);
}

char	**ft_split(char const *s, char c)
{
	char	**tab;
	int		x;
	size_t	i;

	x = 0;
	i = 0;
	tab = malloc (sizeof(char *) * (deftab(s, c) + 1));
	if (!tab)
		return (0);
	while (s[i])
	{
		while (s[i] && s[i] == c)
			i++;
		if (s[i] != c && s[i])
		{
			tab[x] = ft_strndup(tab[x], (char *) &s[i], c);
			if (ft_tab_free(tab, x) == 1)
				return (NULL);
			x++;
		}
		while (s[i] && s[i] != c)
			i++;
	}
	tab[x] = NULL;
	return (tab);
}
