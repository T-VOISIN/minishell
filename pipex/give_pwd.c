/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   give_pwd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: titouanvoisin <titouanvoisin@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 12:43:37 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/07 08:49:17 by titouanvois      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ft_free(char **dest)
{
	size_t	i;

	i = 0;
	while (dest[i])
	{
		free(dest[i]);
		i++;
	}
	free (dest);
}

char	**find_start(char **env)
{
	char	**start;
	int		i;

	i = 0;
	while (env[i])
	{
		if (ft_strncmp(env[i], "PATH=", 5) == 0)
			break ;
		i++;
	}
	if (env[i] == NULL)
		return (NULL);
	start = ft_split(&env[i][5], ':');
	return (start);
}

char	*ft_strjoinn(const char *s1, char *s2)
{
	char	*dest;
	int		i;
	int		y;

	if (!s1)
		return (s2);
	dest = malloc (sizeof (char) * ((ft_strlen(s1) + ft_strlen(s2) + 1)));
	if (!dest)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		dest[i] = s1[i];
		i++;
	}
	y = 0;
	while (s2 && s2[y])
	{
		dest[i + y] = s2[y];
		y++;
	}
	dest[i + y] = '\0';
	free (s2);
	return (dest);
}

char	*ft_strjoin_fs1(char *s1, char *s2, int ind, t_data *t)
{
	char	*dest;

	dest = NULL;
	dest = force_join (s1, s2);
	if (ind == 1 && s1)
		free (s1);
	if (ind == 2 && s2)
		free (s2);
	if (ind == 3)
	{
		if (s1)
			free (s1);
		if (s2)
			free (s2);
	}
	if (dest == NULL && t)
		error (MALLOC_ERROR, t);
	if (dest == NULL && t == NULL)
		return (NULL);
	return (dest);
}

char	*ft_srchr(char *str, char c)
{
	int		i;
	int		y;
	char	*dest;

	i = 0;
	if (str[0] == '\0')
		return (NULL);
	while (str[i])
	{
		if (str[i] == c)
			break ;
		i++;
	}
	y = 0;
	dest = malloc(sizeof (char) * (i + 1));
	if (!dest)
		return (free (str), NULL);
	while (y < i)
	{
		dest[y] = str[y];
		y++;
	}
	dest[y] = '\0';
	return (dest);
}
