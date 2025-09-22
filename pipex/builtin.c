/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 17:38:09 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/05 15:36:17 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	check_built_in(char **s, t_data *t)
{
	if (!*s)
		return (-1);
	if (ft_strncmp(s[0], "echo", 4) == 0 && (!s[0][4] || s[0][4] == ' '))
		t->back = ft_echo(t);
	else if (ft_strncmp(s[0], "env", 3) == 0 && (!s[0][3] || s[0][3] == ' '))
		t->back = ft_env(s, &t->env, t);
	else if (ft_strncmp(s[0], "exit", 4) == 0 && (!s[0][4] || s[0][4] == ' '))
		t->back = ft_exit(s + 1, t);
	else if (ft_strncmp(s[0], "pwd", 3) == 0 && (!s[0][3] || s[0][3] == ' '))
		t->back = ft_pwd(t, s);
	else if (ft_strncmp(s[0], "cd", 2) == 0 && (!s[0][2] || s[0][2] == ' '))
		t->back = ft_cd(s + 1, t);
	else if (ft_strncmp(s[0], "export", 6) == 0 && (!s[0][6] || s[0][6] == ' '))
		t->back = ft_export(s + 1, t);
	else if (ft_strncmp(s[0], "unset", 5) == 0 && (!s[0][5] || s[0][5] == ' '))
		ft_unset(s + 1, t);
	else
		return (-1);
	return (0);
}

int	is_buitin(char *s)
{
	if (!*s)
		return (1);
	if (ft_strncmp(s, "echo", 4) == 0 && s[4] == '\0')
		return (0);
	else if (ft_strncmp(s, "env", 3) == 0 && s[3] == '\0')
		return (0);
	else if (ft_strncmp(s, "exit", 4) == 0 && s[4] == '\0')
		return (0);
	else if (ft_strncmp(s, "pwd", 3) == 0 && s[3] == '\0')
		return (0);
	else if (ft_strncmp(s, "cd", 2) == 0 && s[2] == '\0')
		return (0);
	else if (ft_strncmp(s, "export", 6) == 0 && s[6] == '\0')
		return (0);
	else if (ft_strncmp(s, "unset", 5) == 0 && s[5] == '\0')
		return (0);
	else
		return (1);
}

int	select_fd(t_data *d)
{
	star_close(F_IN, d);
	star_close(P_IN, d);
	star_close(SAVE, d);
	if (d->fd[F_OUT] != -2)
	{
		star_close(P_IN, d);
		return (F_OUT);
	}
	if (d->fd[P_OUT] != -2)
	{
		d->fd[F_OUT] = d->fd[P_OUT];
		return (d->fd[F_OUT]);
	}
	d->fd[F_OUT] = STDOUT_FILENO;
	return (d->fd[F_OUT]);
}
