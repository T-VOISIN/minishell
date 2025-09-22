/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_clean.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 12:44:28 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/05 13:58:23 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	clean_fork(t_data *data)
{
	if (data->pid)
		free (data->pid);
	if (data->cmd_e)
		ft_free_split(&data->cmd_e, 0);
	free_parse(data, 0);
	data->pid = NULL;
	if (data->cmd)
		free (data->cmd);
	free_end(data);
}

int	no_command(char ***path, char *cmd, t_data *d)
{
	ft_putstr_fdx(cmd, 2, ": command not found", 1);
	ft_free_split(path, -1);
	clean_fork(d);
	exit (127);
	return (127);
}
