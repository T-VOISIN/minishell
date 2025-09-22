/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlen.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/04 14:35:10 by niroched          #+#    #+#             */
/*   Updated: 2025/04/25 10:13:58 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (i);
	while (s[i])
		i++;
	return (i);
}

static int	ft_tablen(char **tab)
{
	int	i;

	i = 0;
	if (!tab || !*tab)
		return (0);
	while (tab[i])
	{
		i++;
	}
	return (i);
}

static char	**cpy_tab1(char **dest, char **src, int x, int size_s)
{
	int	i;

	i = 0;
	while (src[i])
	{
		if (i < x)
			dest[i] = src[i];
		else
			dest[i + size_s - 1] = src[i];
		i++;
	}
	dest[i + size_s - 1] = NULL;
	free (src);
	return (dest);
}

static char	**cpy_tab2(char **dest, char **src, int x)
{
	int	i;

	i = 0;
	while (src[i])
	{
		dest[i + x] = src[i];
		i++;
	}
	free (src);
	return (dest);
}

char	**enlarge_tab(char **tab, int x)
{
	char	**temp;
	char	**newtab;
	int		size_temp;
	int		size_tab;

	if (!tab)
		return (NULL);
	size_tab = ft_tablen(tab);
	temp = ft_split(tab[x], ' ');
	size_temp = ft_tablen(temp);
	if (size_temp <= 0)
		return (tab);
	free (tab[x]);
	newtab = malloc(sizeof(char *) * (size_tab + size_temp + 1));
	if (!newtab)
	{
		ft_tab_free(temp, size_temp - 1);
		return (NULL);
	}
	newtab[size_tab + size_temp] = NULL;
	newtab = cpy_tab1(newtab, tab, x, size_temp);
	newtab = cpy_tab2(newtab, temp, x);
	return (newtab);
}
