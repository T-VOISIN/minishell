/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 12:44:08 by tvoisin           #+#    #+#             */
/*   Updated: 2025/04/09 12:44:10 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static char	*pip_strndup(char *mtr, char *str, char *cmd, char c)
{
	size_t	i;
	size_t	size;

	i = 0;
	size = 0;
	while (str[size] != c && str[size] != '\0')
		size++;
	while (cmd[i])
		i++;
	mtr = malloc (sizeof(char) * (size + i + 2));
	if (!mtr)
		return (0);
	i = 0;
	while (i < size)
	{
		mtr[i] = str[i];
		i++;
	}
	mtr[i] = '/';
	i = 0;
	while (cmd[i++])
		mtr[size + i] = cmd[i - 1];
	mtr[size + i] = '\0';
	return (mtr);
}

static size_t	pip_deftab(char const *s, char c)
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

static int	pip_check_free(char **tab, int x)
{
	if (tab[x] != 0)
		return (0);
	while (x >= 0)
	{
		free(tab[x]);
		x--;
	}
	free (tab);
	return (1);
}

char	**pip_split(int *size, char *s, char *cmd, char c)
{
	char	**tab;
	size_t	i;

	*size = 0;
	i = 0;
	tab = malloc (sizeof(char *) * (pip_deftab(s, c) + 1));
	if (!tab)
		return (0);
	while (s[i])
	{
		while (s[i] && s[i] == c)
			i++;
		if (s[i] != c && s[i])
		{
			tab[*size] = pip_strndup(tab[*size], &s[i], cmd, c);
			if (pip_check_free(tab, *size) == 1)
				return (NULL);
			(*size)++;
		}
		while (s[i] && s[i] != c)
			i++;
	}
	tab[*size] = NULL;
	return (tab);
}

int	ft_free_split(char ***s, int back)
{
	int	i;

	if (!s || !*s)
		return (back);
	i = 0;
	while ((*s)[i])
	{
		if ((*s)[i])
			free ((*s)[i]);
		(*s)[i] = NULL;
		i++;
	}
	free(*s);
	*s = NULL;
	return (back);
}
