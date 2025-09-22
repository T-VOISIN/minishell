/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_parent.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 17:40:11 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/05 13:39:26 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	bad_end_execute(t_data *d, int back)
{
	if (d->fd[CDUP] == 1)
		free (d->path_cmd);
	if (d->cmd_e)
		ft_free_split(&d->cmd_e, 0);
	d->cmd_e = NULL;
	free_parse(d, 0);
	free(d->pid);
	d->pid = NULL;
	if (d->input)
	{
		free(d->input);
		d->input = NULL;
	}
	d->enw = free_array(d->enw, size_env(d->enw));
	free_end(d);
	exit (back);
}

void	wait_final(t_data *d)
{
	int	status;
	int	i;
	int	pid;
	int	temp;

	i = 0;
	temp = d->back;
	while (i < d->nb_cmd)
	{
		pid = waitpid(-1, &status, 0);
		if (pid == -1)
			break ;
		if (pid == d->last_pid)
		{
			if (WIFEXITED(status))
				d->back = WEXITSTATUS(status);
		}
		i++;
	}
	if (temp > d->back)
		d->back = temp;
	if (g_rl_done > 5)
		d->back = g_rl_done;
	free (d->pid);
}

void	parent_process(t_data *d)
{
	star_close(SAVE, d);
	d->fd[SAVE] = dup(d->fd[P_IN]);
	star_close(P_IN, d);
	star_close(P_OUT, d);
	star_close(F_IN, d);
	star_close(F_OUT, d);
}

int	process_next(t_data *t)
{
	if (pipe(t->fd) == -1)
		return (1);
	star_close(P_OUT, t);
	if (t->fd[P_IN] != -2)
		t->fd[SAVE] = dup(t->fd[P_IN]);
	if (t->fd[SAVE] == -1)
		error(DUP_ERROR, t);
	star_close(P_IN, t);
	return (0);
}
