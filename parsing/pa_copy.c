/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pa_copy.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 12:37:53 by tvoisin           #+#    #+#             */
/*   Updated: 2025/04/25 13:28:14 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	free_cyy(t_data *d)
{
	t_parse	*tmp;

	if (!d->cyy)
		return ;
	while (d->cyy)
	{
		tmp = d->cyy->next;
		if (d->cyy->str)
			free(d->cyy->str);
		free(d->cyy);
		d->cyy = tmp;
	}
	d->cyy = NULL;
}

t_parse	*cpy_new(char *s, int flag, t_data *d)
{
	t_parse	*end;

	end = malloc(sizeof(t_parse));
	if (!end)
		return (error (MALLOC_ERROR, d));
	end->str = p_strdup(s);
	if (!end->str)
		return (error(MALLOC_ERROR, d));
	end->flag = flag;
	end->next = NULL;
	end->prev = NULL;
	return (end);
}

t_parse	*next_t(t_parse *t)
{
	while (t && t->flag != EMPTY && t->flag >= INFILE)
		t = t->next;
	if (!t)
		return (NULL);
	return (t);
}

t_parse	*cpy_nodes(t_parse *t, t_data *d)
{
	t_parse	*new;
	t_parse	*head;
	t_parse	*tmp;

	head = NULL;
	tmp = NULL;
	while (t)
	{
		if (t->flag == HEREDOC || t->flag == INFILE || t->flag == NEW_FILE
			|| t->flag == ADD_FILE)
			t = next_t(t);
		if (!t)
			break ;
		new = cpy_new(t->str, t->flag, d);
		if (!new)
			error (MALLOC_ERROR, NULL);
		new->prev = tmp;
		if (!head)
			head = new;
		else
			tmp->next = new;
		tmp = new;
		t = t->next;
	}
	return (head);
}

int	cpy_parse(t_data *d)
{
	t_parse	*p;

	p = d->p_init;
	d->cyy = cpy_nodes(p, d);
	return (0);
}
