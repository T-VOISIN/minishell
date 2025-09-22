/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pa_tab.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 09:50:34 by niroched          #+#    #+#             */
/*   Updated: 2025/05/07 13:05:56 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	parse_close(t_data *d, int x)
{
	int	i;

	star_close(F_OUT, d);
	star_close(F_IN, d);
	if (!x)
	{
		if (d->input)
			free(d->input);
		d->input = NULL;
		unlink_file(d);
		free_parse(d, x);
		d->p_init = NULL;
	}
	if (!d->cmd_e)
		return (x);
	i = 0;
	while (d->cmd_e && d->cmd_e[i])
	{
		if (d->cmd_e[i])
			free (d->cmd_e[i]);
		i++;
	}
	free (d->cmd_e);
	d->cmd_e = NULL;
	return (x);
}

int	little_join(t_parse *p)
{
	t_parse	*current;
	char	*s;

	s = NULL;
	if (!p || !p->next)
		return (0);
	current = p->next;
	if (p->flag == EMPTY || p->flag < CMD)
		return (0);
	if (current->flag == CMD || current->flag > EMPTY)
	{
		s = p_strjoin(p->str, current->str);
		if (!s)
			return (1);
		if (current->flag > p->flag)
			p->flag = current->flag;
		free(p->str);
		p->str = s;
		p->next = current->next;
		free(current->str);
		free(current);
	}
	else
		return (0);
	return (little_join(p));
}

int	join_all(t_data *d)
{
	int	i;

	if (cpy_parse(d))
		return (1);
	if (extra_parse(d))
		return (1);
	d->p = d->p_init;
	while (d->p)
	{
		i = little_join(d->p);
		if (i == 1)
			return (1);
		d->p = d->p->next;
	}
	if (check_flag(d))
	{
		d->back = 2;
		return (free_parse(d, 2));
	}
	return (0);
}

int	select_parse(t_data *d, int y)
{
	int		i;
	t_parse	*p;

	i = 0;
	if (y == 1)
		p = d->cyy;
	if (y == 0)
		p = d->p_init;
	while (p && i < d->i)
	{
		if (p->flag <= D_ADD)
		{
			i++;
		}
		p = p->next;
	}
	if (!p || p->flag <= D_ADD)
		return (2);
	d->p = p;
	return (0);
}

int	parse_tab(t_data *d)
{
	t_parse	*p;
	int		i;

	if (open_all_fd(d))
		return (1);
	i = select_parse(d, 0);
	if (i)
		return (i);
	p = d->p;
	d->cmd_e = malloc(sizeof (char *) * (p_size(d->p) + 1));
	if (!d->cmd_e)
		return (free_parse(d, MALLOC_ERROR));
	while (p && p->flag >= INFILE)
	{
		if (p->flag != EMPTY)
		{
			d->cmd_e[i] = p_strdup(p->str);
			if (ft_tab_free(d->cmd_e, i))
				return (free_parse(d, MALLOC_ERROR));
			i++;
		}
		p = p->next;
	}
	d->cmd_e[i] = NULL;
	return (0);
}
