/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 17:32:27 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/07 11:56:59 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	setup_redir(t_data *data)
{
	star_close (P_IN, data);
	dup_close(SAVE, STDIN_FILENO, data, CDUP);
	dup_close(F_IN, STDIN_FILENO, data, CDUP);
	if (data->i != data->nb_cmd - 1)
		dup_close(P_OUT, STDOUT_FILENO, data, ODUP);
	dup_close(F_OUT, STDOUT_FILENO, data, CDUP);
	star_close(P_OUT, data);
	return (0);
}

int	setup_child_stdout(t_data *data)
{
	setup_redir(data);
	if (is_buitin(data->cmd_e[0]) == 0)
	{
		check_built_in(data->cmd_e, data);
		star_close(F_OUT, data);
		star_close(SAVE, data);
		star_close (SAVE_OUT, data);
		bad_end_execute(data, data->back);
	}
	ft_execute(data->enw, data);
	return (0);
}

int	process_fork(t_data *data)
{
	if (data->nb_cmd == 1 && !is_buitin(data->cmd_e[0]))
		return (check_built_in(data->cmd_e, data));
	if (pipe(data->fd) == -1)
		return (1);
	data->pid[data->i] = fork();
	if (data->pid[data->i] == -1)
		return (1);
	data->last_pid = data->pid[data->i];
	(data->nb_exec)++;
	data->back = 0;
	g_rl_done = 1;
	setup_signal_handlers();
	if (data->pid[data->i] == 0)
	{
		setup_child_stdout(data);
	}
	else
	{
		parent_process(data);
	}
	return (0);
}

int	pipex(t_data *data)
{
	int	i;

	if (data->input[0] == '\0')
		return (0);
	init_pipex(data);
	while (data->i < data->nb_cmd)
	{
		i = parse_tab(data);
		if (i == 0 && g_rl_done != 130)
		{
			if (process_fork(data) == 1)
				error(PIPE_ERROR, data);
		}
		else if (i == 1 && g_rl_done != 130 && process_next(data) == 1)
			error(PIPE_ERROR, data);
		(data->i)++;
	}
	star_close(SAVE, data);
	parse_close(data, 0);
	wait_final(data);
	g_rl_done = 0;
	setup_signal_handlers();
	return (data->back);
}
