/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 17:13:57 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/06 13:28:34 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	bucl_print(int i, char **s, int fd)
{
	while (i < (size_env(s) - 1))
	{
		if (s[i][0] == '\0')
			write(fd, " ", 1);
		else
		{
			ft_putstr_fd(s[i], fd);
			write(fd, " ", 1);
		}
		i++;
	}
	if (s[i][0] != '\0')
		ft_putstr_fd(s[i], fd);
}

int	pass_n(char *s, int *i)
{
	int	x;

	x = 0;
	if (ft_strncmp(s, "-n", 2) == 0)
	{
		x = 1;
		while (s[x] == 'n')
			x++;
	}
	else
		return (-1);
	if (s[x] == '\0')
	{
		i = i + 1;
		return (1);
	}
	return (-1);
}

int	retur_echo(char **s, int i, int y, int fd)
{
	while (s[i])
	{
		if (pass_n(s[i], &i) == -1)
			break ;
		i++;
		y++;
	}
	if (i < size_env(s))
		bucl_print(i, s, fd);
	return (y);
}

char	**del_ec_ex(char **s, char *ex)
{
	int	i;
	int	y;

	i = 0;
	if (!ft_strncmp(s[0], ex, ft_strlen(s[0])))
	{
		free (s[0]);
		while (s[i])
		{
			s[i] = s[i + 1];
			i++;
		}
	}
	else
	{
		y = ft_strlen(ex) + 1;
		while (s[0][i + y])
		{
			s[0][i] = s[0][i + y];
			i++;
		}
		s[0][i] = '\0';
	}
	return (s);
}

int	ft_echo(t_data *d)
{
	int		i;
	int		y;
	char	**s;
	int		fd;

	fd = select_fd(d);
	y = 0;
	i = 0;
	select_parse(d, 1);
	s = parse_echo(d->p, d);
	s = del_ec_ex(s, "echo");
	if (s[0] == NULL)
	{
		s = free_array(s, 2);
		write(fd, "\n", 1);
		return (0);
	}
	y = retur_echo(s, i, y, fd);
	if (y == 0)
		write(fd, "\n", 1);
	star_close(F_OUT, d);
	s = free_array(s, size_env(d->cmd_e));
	return (0);
}
