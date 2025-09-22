/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 11:23:19 by tvoisin           #+#    #+#             */
/*   Updated: 2025/04/17 14:29:07 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	access_print_env(char **env)
{
	char	**all;
	int		i;

	all = find_start(env);
	if (!all)
		return (1);
	i = 0;
	while (all[i])
	{
		if (!ft_strncmp(all[i], "/bin", ft_strlen(all[i]))
			|| !ft_strncmp(all[i], "/usr/bin", ft_strlen(all[i])))
		{
			all = free_array(all, size_env(all));
			return (0);
		}
		i++;
	}
	all = free_array(all, size_env(all));
	return (1);
}

int	ft_env(char **s, t_env **t, t_data *d)
{
	t_env	*tmp;
	int		fd;

	fd = select_fd(d);
	if (size_env(s) > 1)
	{
		ft_putstr_fd("bash: env: too many arguments\n", 2);
		return (127);
	}
	if (access_print_env(d->enw) && d->fd[CDUP] == 0)
	{
		ft_putstr_fd("bash: env: No such file or directory\n", 2);
		return (127);
	}
	tmp = *t;
	while (tmp)
	{
		if (tmp->flag == 0 || tmp->flag == 2)
		{
			ft_putstr_fd(tmp->name, fd);
			write (fd, "\n", 1);
		}
		tmp = tmp->next;
	}
	return (0);
}
