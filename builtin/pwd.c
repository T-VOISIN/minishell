/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 10:48:28 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/05 11:40:35 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	ft_pwd(t_data *t, char **s)
{
	int		fd;
	char	*tmp;

	fd = select_fd(t);
	(void)s;
	tmp = getcwd(NULL, 0);
	if (!tmp)
	{
		free (tmp);
		ft_putstr_fd("pwd : error: getcwd: cannot access\n", 2);
		return (1);
	}
	ft_putstr_fd(tmp, fd);
	write(fd, "\n", 1);
	free(tmp);
	return (0);
}

t_env	*get_envi(char *str, t_env **t)
{
	t_env	*temp;

	temp = *t;
	while (temp->next)
	{
		if (ft_strncmp(str, temp->name, ft_strlen(str)) == 0
			&& (temp->name[ft_strlen(str)] == '\0'
				|| temp->name[ft_strlen(str)] == '='))
			return (temp);
		temp = temp->next;
	}
	return (temp);
}

int	create_env_node(t_data *t)
{
	t_env	*new;
	t_env	*target;

	new = new_env("OLDPWD=", t->pwd, 0);
	if (!new)
		return (-2);
	target = get_envi("HOME=", &t->env);
	new->next = target->next;
	target->next = new;
	return (0);
}

int	change_oldpwd(t_data *t)
{
	t_env	*target;

	target = get_envi("OLDPWD=", &t->env);
	free(target->name);
	target->name = ft_strjoin("OLDPWD=", t->pwd);
	if (!target->name)
		return (-2);
	target->val = ft_strchr(target->name, '=');
	target->flag = return_flag(target->val, target->name);
	return (0);
}
