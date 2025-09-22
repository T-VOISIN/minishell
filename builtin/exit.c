/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 17:14:16 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/05 11:40:10 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

long long	ft_atoii(const char *str)
{
	long long	nb;
	int			sign;
	size_t		i;

	i = 0;
	nb = 0;
	sign = 1;
	if (!str)
		return (0);
	while ((str[i] >= '\t' && str[i] <= '\r') || str[i] == ' ')
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -sign;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		if (nb != 0 && (size_t) - 1 / nb <= 10)
			return (-1 * sign > 0);
		nb = nb * 10 + str[i] - '0';
		i++;
	}
	return (nb * sign);
}

int	limits_atoi(char *s)
{
	long long	nb;

	nb = ft_atoii(s);
	if (nb > 255 || nb < -255)
		nb = nb % 256;
	if (nb < 0)
		nb = 256 + nb;
	return (nb);
}

int	retur_exit(char **s, t_data *t, int i)
{
	int	ex;

	if (i == 1)
	{
		ft_putstr_fd("exit\n", 2);
		ex = t->back;
		free_end(t);
		exit (ex);
	}
	if (i == 2)
	{
		ft_putstr3("exit\n", "bash: exit: too many arguments", "\n", 2);
		t->back = 1;
		return (1);
	}
	if (i == 3)
	{
		ft_putstr3("exit\n", "bash: exit:", s[0], 2);
		ft_putstr_fd(": numeric argument required\n", 2);
		free_end(t);
		exit (2);
	}
	return (0);
}

int	check_alph(char *s)
{
	int	i;

	if (ft_isdigit(s[0]) == 0 && s[0] != '+' && s[0] != '-')
		return (1);
	if (s[0] == '+' && (ft_strlen(s) > 20
			|| (ft_strlen(s) == 20 && s[19] > '7')))
		return (1);
	if (s[0] == '-' && (ft_strlen(s) > 20
			|| (ft_strlen(s) == 20 && s[19] > '8')))
		return (1);
	if (ft_isdigit(s[0]) != 0 && (ft_strlen(s) > 19
			|| (ft_strlen(s) == 19 && s[18] > '7')))
		return (1);
	i = 1;
	while (s[i])
	{
		if (ft_isdigit(s[i]) == 0)
			return (1);
		i++;
	}
	return (0);
}

int	ft_exit(char **s, t_data *t)
{
	int	i;

	i = 0;
	free(t->pid);
	t->pid = NULL;
	if (s[0] == NULL)
		retur_exit(s, t, 1);
	if (check_alph(s[0]) == 1)
		retur_exit(s, t, 3);
	if (size_env(s) > 1)
		return (retur_exit(s, t, 2));
	i = limits_atoi(s[0]) % 256;
	free_end(t);
	write (1, "exit\n", 5);
	exit (i);
}
