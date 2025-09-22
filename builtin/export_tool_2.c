/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_tool_2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 17:13:37 by tvoisin           #+#    #+#             */
/*   Updated: 2025/04/17 10:51:39 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	change_content(char *start, char *end, t_env **t)
{
	t_env	*target;

	target = get_envi(start, t);
	free(target->name);
	target->name = ft_strjoin(start, end);
	if (!target->name)
	{
		free (start);
		free (end);
		return (-2);
	}
	target->val = ft_strchr(target->name, '=');
	target->flag = return_flag(target->val, target->name);
	return (0);
}

int	add_arg_env(char *all, char *end, t_env **t)
{
	t_env	*target;
	t_env	*new;

	new = new_env(all, end, 0);
	if (!new)
		return (0);
	target = ft_last(t);
	target->next = new;
	new->next = NULL;
	return (1);
}

char	*bye_c(char *s, char c)
{
	size_t	i;
	size_t	y;

	i = 0;
	while (s[i] != c)
		i++;
	y = i;
	i++;
	while (s[i])
	{
		s[y] = s[i];
		y++;
		i++;
	}
	s[y] = '\0';
	return (s);
}

int	add_export(t_data *t, char *s, int i)
{
	char	*name;
	char	*content;

	if (i == -3)
	{
		s = bye_c(s, '+');
		i = check_valid_name(s);
	}
	name = ft_strncpy(s, i);
	content = ft_strncpy(s + i, ft_strlen(s + i));
	if (!name || !content)
	{
		if (name)
			free(name);
		if (content)
			free(content);
		return (-2);
	}
	if (get_env(name, &t->env) == 0)
		i = change_content(name, content, &t->env);
	else
		i = add_arg_env(name, content, &t->env);
	free(name);
	free(content);
	return (i);
}
