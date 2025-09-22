/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 15:12:24 by tvoisin           #+#    #+#             */
/*   Updated: 2025/04/25 13:45:01 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

t_env	*ft_last(t_env **lst)
{
	t_env	*temp;

	if (!lst)
		return (NULL);
	temp = *lst;
	while (temp->next != NULL)
		temp = temp->next;
	return (temp);
}

int	check_valid_name(char *s)
{
	int	i;

	if (ft_isalpha((char)s[0]) == 0 && s[0] != '_')
		return (-1);
	i = 1;
	while (s[i] && s[i] != '=' && s[i] != '+')
	{
		if (ft_isalnum(s[i]) == 0 && s[i] != '_' && s[i] != '+')
			return (-1);
		i++;
	}
	if (s[i] == '+' && s[i + 1] == '=')
	{
		i++;
		return (-3);
	}
	if (s[i] != '=' && s[i] != '+')
		return (-2);
	if ((s[i] == '=' && s[i + 1] == '=') || (s[i] == '+' && s[i + 1] != '='))
		return (-1);
	return (i);
}

int	export(char *s, t_data *t)
{
	int		i;

	i = check_valid_name(s);
	if (i == -1)
	{
		ft_putstr_fd("bash: export: not a valid identifier\n", 2);
		return (0);
	}
	else if (i == -2 && get_env(s, &t->env) != 0)
		i = add_arg_env(s, NULL, &t->env);
	else if (i > 0 || i == -3)
		i = add_export(t, s, i);
	if (i == 1)
		return (1);
	return (0);
}

int	ft_export(char **s, t_data *t)
{
	int		i;
	int		fd;
	char	**cmd;

	if (t->cmd)
	{
		free(t->cmd);
		t->cmd = NULL;
	}
	fd = select_fd(t);
	if (s[0] == NULL)
		return (print_env_exp(t, fd));
	select_parse(t, 1);
	cmd = parse_export(t->p, t);
	cmd = del_ec_ex(cmd, "export");
	i = 0;
	while (cmd[i])
	{
		if (export(cmd[i], t) == 0)
			t->back = 1;
		i++;
	}
	cmd = free_array(cmd, size_env(cmd));
	return (t->back);
}
