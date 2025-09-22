/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 17:31:44 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/05 13:57:37 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	ft_close(int *fd, t_data *data)
{
	if (*fd == -1)
		*fd = -2;
	if (*fd != -2)
	{
		if (close (*fd) == -2)
		{
			error(CLOSE_ERROR, data);
			return (1);
		}
		*fd = -2;
	}
	return (1);
}

int	ft_putstr_fdx(char *s, int fd, char *s2, int x)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	write(fd, s, i);
	if (s2)
	{
		i = 0;
		while (s2[i])
			i++;
		write(fd, s2, i);
	}
	while (x)
	{
		write(fd, "\n", 1);
		x--;
	}
	return (1);
}

t_parse	*error(int x, t_data *data)
{
	if (x == PIPE_ERROR)
		perror("Pipe error");
	else if (x == PID_ERROR)
		perror("Fork error");
	else if (x == MALLOC_ERROR)
		perror("Malloc error");
	else if (x == CLOSE_ERROR)
		perror("Close error");
	else if (x == OPEN_ERROR)
		perror("Open error");
	else if (x == DUP_ERROR)
		perror("Duplication error");
	else if (x == EXEC_ERROR)
	{
		perror("Execution error");
		exit(127);
	}
	if (x != ACCESS_F_ERROR)
	{
		clean_fork(data);
		exit(1);
	}
	return (NULL);
}

int	fd_close_all(t_data *d)
{
	star_close(P_IN, d);
	star_close(P_OUT, d);
	star_close(F_IN, d);
	star_close(F_OUT, d);
	star_close (SAVE_OUT, d);
	star_close (SAVE, d);
	if (d->pid)
		free(d->pid);
	if (d->cmd_e)
		free_array(d->cmd_e, size_env(d->cmd_e));
	if (d->file)
		free(d->file);
	return (0);
}
