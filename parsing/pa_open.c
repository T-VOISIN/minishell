/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pa_open.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 10:05:46 by niroched          #+#    #+#             */
/*   Updated: 2025/05/07 11:13:25 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	p_del_node(t_data *d, int x)
{
	t_parse	*before;
	t_parse	*temp;

	before = NULL;
	if (d->p != d->p_init)
	{
		before = d->p_init;
		while (before->next != d->p)
			before = before->next;
	}
	while (x && d->p)
	{
		temp = d->p;
		d->p = d->p->next;
		if (temp->str)
			free (temp->str);
		free (temp);
		x--;
	}
	if (!before)
		d->p_init = d->p;
	else
		before->next = d->p;
}

static int	open_heredoc(t_data *d)
{
	char	*limiter;
	int		type;
	int		size;

	type = CMD;
	if (bad_open(F_IN, d))
		return (1);
	if (d->p->next->flag != CMD)
		type += 2;
	limiter = d->p->next->str;
	size = p_strlen(limiter);
	d->fd[F_IN] = open(d->file[d->i], O_CREAT | O_TRUNC | O_WRONLY, 0600);
	if (d->fd[F_IN] == -1)
	{
		star_close(F_OUT, d);
		return (1);
	}
	ft_here_doc(limiter, d, type, size);
	d->fd[F_IN] = open(d->file[d->i], O_RDONLY);
	if (d->fd[F_IN] == -1)
		return (star_close(F_OUT, d));
	p_del_node(d, 2);
	if (g_rl_done == 130)
		return (1);
	return (0);
}

static int	open_outfile(t_data *d)
{
	d->cmd = d->p->next->str;
	if (ft_strncmp(d->cmd, "/dev/stdout", 12))
	{
		star_close(F_OUT, d);
		if (access(d->cmd, F_OK) != -1 && access(d->cmd, W_OK) == -1)
		{
			d->back = 1;
			ft_putstr_fdx("minishell: ", 2, "", 0);
			perror(d->cmd);
			return (1);
		}
		if (d->p->flag == NEW_FILE)
			d->fd[F_OUT] = open(d->cmd, O_CREAT | O_TRUNC | O_WRONLY, 0664);
		else if (d->p->flag == ADD_FILE)
			d->fd[F_OUT] = open(d->cmd, O_CREAT | O_APPEND | O_WRONLY, 0664);
		if (d->fd[F_OUT] == -1)
		{
			d->back = 1;
			ft_putstr_fdx("minishell: ", 2, "", 0);
			perror(d->cmd);
			return (1);
		}
	}
	p_del_node(d, 2);
	return (0);
}

static int	open_infile(t_data *d)
{
	char	*file;

	file = d->p->next->str;
	if (ft_strncmp(file, "/dev/stdin", 11))
	{
		star_close(F_IN, d);
		d->fd[F_IN] = open(file, O_RDONLY);
		if (d->fd[F_IN] == -1)
		{
			d->back = 1;
			ft_putstr_fdx("minishell: ", 2, "", 0);
			perror(file);
			return (1);
		}
	}
	p_del_node(d, 2);
	return (0);
}

int	open_all_fd(t_data *d)
{
	int	i;

	i = 0;
	parse_close (d, 1);
	if (select_parse(d, 0))
		return (1);
	while (!i && d->p && d->p->flag >= INFILE)
	{
		while (d->p && d->p->flag >= CMD)
			d->p = d->p->next;
		if (!d->p || d->p->flag < INFILE)
			return (0);
		if (d->p->flag == ADD_FILE || d->p->flag == NEW_FILE)
			i = open_outfile(d);
		else if (d->p->flag == INFILE)
			i = open_infile(d);
		else if (d->p->flag == HEREDOC)
		{
			i = open_heredoc(d);
		}
	}
	d->back = i;
	return (i);
}
