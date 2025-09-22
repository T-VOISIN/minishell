/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/14 11:36:05 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/05 11:41:04 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	delete_node(t_env **t, t_env *delete_n)
{
	t_env	*prev;

	if (t == NULL || *t == NULL || delete_n == NULL)
		return ;
	if (*t == delete_n)
		*t = delete_n->next;
	else
	{
		prev = *t;
		while (prev->next != delete_n)
			prev = prev->next;
		prev->next = delete_n->next;
	}
	free(delete_n->name);
	free(delete_n);
}

void	delete_arg(char *s, int i, t_env **t)
{
	t_env	*target;

	(void)i;
	target = get_envi(s, t);
	delete_node(t, target);
}

int	unset(char *s, t_data *t)
{
	int	i;

	i = check_valid_name(s);
	if (i == -1)
		return (0);
	if (get_env(s, &t->env) == 0)
		delete_arg(s, i, &t->env);
	return (0);
}

int	ft_unset(char **s, t_data *t)
{
	int	i;

	if (s == NULL)
		return (0);
	i = 0;
	while (s[i])
	{
		unset (s[i], t);
		i++;
	}
	return (0);
}
