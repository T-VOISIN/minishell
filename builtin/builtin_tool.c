/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_tool.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 14:58:12 by tvoisin           #+#    #+#             */
/*   Updated: 2025/04/17 10:47:17 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*new_temp(char *s, t_data *t)
{
	char	*temp1;
	char	*temp;

	temp = NULL;
	temp1 = ft_strjoin(t->pwd, "/");
	if (!temp1)
		return (NULL);
	if (s[ft_strlen(s) - 1] == '/')
	{
		s = ft_strncpy(s, ft_strlen(s) - 1);
		if (!s)
			return (NULL);
		temp = ft_strjoin(temp1, s);
		free(temp1);
		free (s);
	}
	else
	{
		temp = ft_strjoin(temp1, s);
		free(temp1);
	}
	return (temp);
}

char	**init_env_char(char **env, t_env **t, int size)
{
	int		i;
	t_env	*temp;

	env = malloc (sizeof(char *) * (size + 1));
	if (!env)
		return (NULL);
	temp = *t;
	i = 0;
	while (temp)
	{
		env[i] = ft_strncpy(temp->name, ft_strlen(temp->name));
		if (!env[i])
		{
			while (--i > 0)
				free(env[i]);
			free(env);
			return (NULL);
		}
		i++;
		temp = temp->next;
	}
	env[i] = NULL;
	return (env);
}

int	size_env(char **env)
{
	int	i;

	if (env[0] == NULL)
		return (0);
	i = 0;
	while (env[i])
		i++;
	return (i);
}

int	ft_lsts(t_env *lst)
{
	int		i;
	t_env	*temp;

	i = 0;
	temp = lst;
	while (temp)
	{
		temp = temp->next;
		i++;
	}
	return (i);
}

t_env	*new_env(char *start, char *end, int x)
{
	t_env	*new;

	new = malloc(sizeof(t_env));
	if (!new)
		return (NULL);
	if (!end)
		new->name = ft_strdup(start);
	else
		new->name = ft_strjoin(start, end);
	if (!new->name)
	{
		free(new);
		return (NULL);
	}
	new->val = ft_strchr(new->name, '=');
	new->flag = return_flag(new->val, new->name);
	new->next = NULL;
	if (x == 1)
		free (start);
	return (new);
}
