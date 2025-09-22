/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_fd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 17:28:36 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/07 11:07:44 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	def_nb_cmd(t_data *data)
{
	int		nb;
	t_parse	*p;

	nb = 1;
	p = data->p_init;
	while (p)
	{
		if (p->flag >= PIPE && p->flag <= D_ADD)
			nb++;
		p = p->next;
	}
	return (nb);
}

void	init_pipex(t_data *data)
{
	data->i = 0;
	data->p = data->p_init;
	data->pid = malloc(sizeof(pid_t) * (data->nb_cmd));
	if (!data->pid)
		error(MALLOC_ERROR, data);
	data->path_cmd = NULL;
	data->cmd = NULL;
	data->cmd_e = NULL;
	data->fd[F_OUT] = -2;
	data->fd[F_IN] = -2;
	data->fd[P_IN] = -2;
	data->fd[P_OUT] = -2;
	data->fd[SAVE] = -2;
	data->fd[SAVE_OUT] = -2;
	data->nb_exec = 0;
	data->last_pid = -2;
	if (g_rl_done == 1300)
	{
		data->back = 130;
		g_rl_done = 0;
	}
}

int	star_close(int fd, t_data *d)
{
	if (d->fd[fd] == -1)
		d->fd[fd] = -2;
	if (d->fd[fd] > 1)
	{
		if (close(d->fd[fd]) == -1)
		{
			d->fd[fd] = -2;
			error(CLOSE_ERROR, d);
		}
		d->fd[fd] = -2;
	}
	return (0);
}

int	dup_close(int fd_src, int fd_dst, t_data *t, int opt)
{
	int	*fd;

	fd = &t->fd[fd_src];
	if (*fd == -2)
		return (0);
	if (fd_dst == STDIN_FILENO)
	{
		if (dup2(*fd, STDIN_FILENO) == -1)
			error(DUP_ERROR, t);
	}
	if (fd_dst == STDOUT_FILENO)
	{
		if (dup2(*fd, STDOUT_FILENO) == -1)
			error(DUP_ERROR, t);
	}
	if (opt == CDUP)
		star_close(fd_src, t);
	return (0);
}
