/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exec.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 17:12:17 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/07 11:48:13 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*give_pwd(char *str, char **env, t_data *t)
{
	char	**start;
	char	*end;
	char	*dest;
	int		i;

	start = find_start(env);
	if (!start)
		return (str);
	end = ft_strjoin_fs1("/", str, 0, t);
	i = 0;
	while (start && start[i])
	{
		dest = ft_strjoin_fs1(start[i], end, 0, t);
		if (access(dest, F_OK | X_OK) == 0)
		{
			free (end);
			ft_free(start);
			return (dest);
		}
		free(dest);
		i++;
	}
	free(end);
	ft_free(start);
	return (str);
}

static char	*find_pwd_noenv(char *s)
{
	char	*dest;

	dest = ft_strjoin_fs1("/usr/bin/", s, 0, NULL);
	if (access(dest, F_OK | X_OK) == 0)
		return (dest);
	free (dest);
	dest = ft_strjoin_fs1("/bin/", s, 0, NULL);
	if (access(dest, F_OK | X_OK) == 0)
		return (dest);
	free (dest);
	return (s);
}

void	error_exec(int i, t_data *data)
{
	if (i == 1)
	{
		ft_putendl_fd(" Is a directory", 2);
		bad_end_execute(data, 126);
	}
	if (i == 2)
	{
		ft_putstr3(data->cmd_e[0], ": command not found", "\n", 2);
		bad_end_execute(data, 127);
	}
	if (i == 3)
	{
		perror (data->cmd_e[0]);
		bad_end_execute(data, 126);
	}
	if (i == 4)
	{
		if (!access(data->path_cmd, F_OK) || !access(data->path_cmd, X_OK))
			error_exec(1, data);
		perror("execve :");
		bad_end_execute(data, 127);
	}
}

void	ft_exec_noenv(t_data *data, char **enw)
{
	if (data->cmd_e[0][0] == '\0')
		error_exec(2, data);
	data->path_cmd = find_pwd_noenv(data->cmd_e[0]);
	if ((data->path_cmd[0] != '/' && data->path_cmd[0] != '.')
		|| !data->path_cmd)
		error_exec(2, data);
	if (access(data->path_cmd, F_OK))
		error_exec(2, data);
	if (access(data->path_cmd, X_OK))
		error_exec(3, data);
	if (execve(data->path_cmd, data->cmd_e, enw) == -1)
		error_exec(4, data);
	free (data->path_cmd);
	exit(0);
}

int	ft_execute(char **enw, t_data *data)
{
	if (data->fd[CDUP] == 1)
		ft_exec_noenv(data, enw);
	if (data->cmd_e[0][0] == '\0')
		error_exec(2, data);
	data->path_cmd = give_pwd(data->cmd_e[0], enw, data);
	if ((data->path_cmd[0] != '/' && data->path_cmd[0] != '.')
		|| !data->path_cmd)
		error_exec(2, data);
	if (access(data->path_cmd, F_OK))
		error_exec(2, data);
	if (access(data->path_cmd, X_OK))
		error_exec(3, data);
	else if (execve(data->path_cmd, data->cmd_e, enw) == -1)
		error_exec(4, data);
	free (data->path_cmd);
	exit(0);
}
