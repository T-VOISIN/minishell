/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_tool2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 11:12:37 by tvoisin           #+#    #+#             */
/*   Updated: 2025/04/28 13:43:14 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	return_flag(char *str, char *start)
{
	if (str == NULL)
		return (1);
	if (start[0] == '_' && start[1] == '=')
		return (2);
	return (0);
}

size_t	nb_backslash(char *str)
{
	int		i;
	size_t	cpt;

	i = 0;
	cpt = 0;
	while (str[i])
	{
		if (str[i] == '/')
			cpt++;
		i++;
	}
	return (cpt);
}

int	return_error_cd(char *s, t_data *t, int ind)
{
	if (ind == 1)
	{
		ft_putstr_fd("cd: HOME no set\n", 2);
		t->back = 1;
		return (1);
	}
	if (access(s, F_OK) != 0)
		ft_putstr_fd("cd: No such file or directory\n", 2);
	else if (access(s, X_OK) != 0)
		ft_putstr_fd("cd: permission denied\n", 2);
	else
		ft_putstr_fd("cd: Not a directory\n", 2);
	t->back = 1;
	return (1);
}
