/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pa_heredoc.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 09:50:56 by niroched          #+#    #+#             */
/*   Updated: 2025/05/06 15:18:12 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "get_next_line.h"

int	bad_open(int fd, t_data *d)
{
	star_close(fd, d);
	if (!d->p->next)
		ft_putendl_fd("syntax error near unexpected token `newline'", 2);
	else if ((!d->i && d->p_init->flag == PIPE) || d->p->next->flag == PIPE)
		ft_putendl_fd("syntax error near unexpected token `|'", 2);
	else if (d->p->next->flag == INFILE)
		ft_putendl_fd("syntax error near unexpected token `<'", 2);
	else if (d->p->next->flag == HEREDOC)
		ft_putendl_fd("syntax error near unexpected token `<<'", 2);
	else if (d->p->next->flag == NEW_FILE)
		ft_putendl_fd("syntax error near unexpected token `>'", 2);
	else if (d->p->next->flag == ADD_FILE)
		ft_putendl_fd("syntax error near unexpected token `>>'", 2);
	else
	{
		return (0);
	}
	d->back = 2;
	star_close(F_IN, d);
	star_close(F_OUT, d);
	return (free_parse(d, 2));
}

int	pip_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	if (!s1 || !s2)
		return (1);
	while (i < n)
	{
		if (!s1[i] || !s2[i] || s1[i] != s2[i])
			return (1);
		i++;
	}
	if ((s2[n] == '\n' && s2[n + 1] == '\0'))
		return (0);
	return (1);
}

void	exit_eof(t_data *d, char *limiter)
{
	if (g_rl_done == 2)
	{
		ft_strnbr("warning: here-document at line ", d->fd[ODUP], 2, 0);
		ft_putstr_fdx(" delimited by end-of-file (wanted `", 2, "", 0);
		ft_putstr_fdx(limiter, 2, "')", 1);
	}
	star_close(F_IN, d);
}

void	last_here(t_data *d)
{
	free (d->cmd);
	star_close(F_IN, d);
	return ;
}

void	ft_here_doc(char *limiter, t_data *d, int flag, int size)
{
	if (g_rl_done == 130)
		return (last_here(d));
	g_rl_done = 2;
	setup_signal_handlers();
	d->cmd = get_next_line(0);
	while (d->cmd && g_rl_done == 2)
	{
		(d->fd[ODUP])++;
		if (pip_strncmp(limiter, d->cmd, size) == 0)
		{
			free (d->cmd);
			star_close(F_IN, d);
			return ;
		}
		if (flag == CMD)
			d->cmd = put_expand(d->cmd, d, 1);
		write(d->fd[F_IN], d->cmd, p_strlen(d->cmd));
		free (d->cmd);
		d->cmd = NULL;
		d->cmd = get_next_line(0);
	}
	exit_eof(d, limiter);
}
