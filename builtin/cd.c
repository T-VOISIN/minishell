/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/14 11:30:05 by tvoisin           #+#    #+#             */
/*   Updated: 2025/04/28 14:04:45 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	maj_oldpwd(t_data *t)
{
	int	i;

	if (get_env("OLDPWD", &t->env) == 1)
		i = create_env_node(t);
	else
		i = change_oldpwd(t);
	return (i);
}

static int	maj_pwwd(t_data *t)
{
	t_env	*target;
	char	*temp;

	target = get_envi("PWD=", &t->env);
	free (target->name);
	temp = getcwd(NULL, 0);
	target->name = ft_strjoin("PWD=", temp);
	if (!target->name)
		return (-2);
	target->val = ft_strchr(target->name, '=');
	target->flag = return_flag(target->val, target->name);
	free(t->pwd);
	t->pwd = p_strdup(temp);
	if (!t->pwd)
	{
		free (temp);
		return (-2);
	}
	free(temp);
	return (0);
}

int	ft_cd(char **s, t_data *t)
{
	int		i;
	char	*tmp;

	if (size_env(s) > 1)
	{
		ft_putstr_fd("bash: cd: too many arguments\n", 2);
		return (1);
	}
	if (s[0] == NULL)
	{
		if (!t->home || get_env("HOME", &t->env) == 1)
			return (return_error_cd(s[0], t, 1));
		tmp = p_strdup(t->home);
		i = chdir(tmp);
		free (tmp);
	}
	else
		i = chdir(s[0]);
	if (i == 0 && (maj_oldpwd(t) == -2 || maj_pwwd(t) == -2))
		error(MALLOC_ERROR, t);
	else if (i != 0)
		return (return_error_cd(s[0], t, 0));
	return (0);
}
