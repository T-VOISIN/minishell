/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_tool.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 17:13:48 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/06 13:15:05 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ft_swap( char **a, char **b)
{
	char	*c;

	c = *a;
	*a = *b;
	*b = c;
}

void	sort_env(char **env, int size)
{
	int	i;
	int	y;

	i = 0;
	while (i < size - 1)
	{
		y = 0;
		while (y == 0)
		{
			if (ft_strncmp(env[i], env[i + 1], ft_strlen(env[i])) > 0)
			{
				ft_swap(&env[i], &env[i + 1]);
				y++;
				i = 0;
			}
			else
				i++;
			if (i == size - 1)
				break ;
		}
	}
}

void	ft_putstr_size(char *env, int size, int fd)
{
	int	i;

	i = 0;
	while (i < size)
	{
		ft_putchar_fd(env[i], fd);
		i++;
	}
}

void	print_export(char *env, int y, int fd)
{
	if (ft_strncmp(env, "_=", 2))
	{
		ft_putstr_fd("export ", fd);
		if (y < 0)
		{
			ft_putstr_fd(env, fd);
			write (fd, "\n", 1);
			return ;
		}
		ft_putstr_size(env, y + 1, fd);
		ft_putstr_fd("\"", fd);
		ft_putstr_fd(env + y + 1, fd);
		ft_putstr_fd("\"\n", fd);
	}
}

int	print_env_exp(t_data *t, int fd)
{
	int		i;
	int		size;
	char	**env;
	int		y;

	env = NULL;
	size = ft_lsts(t->env);
	env = init_env_char(env, &t->env, size);
	if (!env)
		return (0);
	if (t->nb_cmd == 1 || t->i == (t->nb_cmd - 1))
		sort_env(env, size);
	i = 0;
	while (i < size)
	{
		y = check_valid_name(env[i]);
		print_export(env[i], y, fd);
		i++;
	}
	ft_freesplit(env, size);
	return (0);
}
