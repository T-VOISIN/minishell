/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_env.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 17:17:21 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/06 16:05:07 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*ft_putnbr_base(unsigned int nbr, char *base, char *str, int i)
{
	unsigned int	temp;

	if (nbr < 0)
	{
		str[i] = '-';
		temp = nbr * -1;
		i++;
	}
	temp = nbr;
	if (temp >= (unsigned int)ft_strlen(base))
	{
		ft_putnbr_base(temp / ft_strlen(base), base, str, i);
		ft_putnbr_base(temp % ft_strlen(base), base, str, ft_strlen(str));
	}
	else
	{
		str[i] = base[temp];
		str[i + 1] = '\0';
	}
	return (str);
}

char	*ft_print_base(int y, char *base)
{
	char	*dest;

	dest = malloc (sizeof(char) * 12);
	if (y == 0)
	{
		dest[0] = '0';
		return (dest);
	}
	dest = ft_putnbr_base(y, base, dest, 0);
	return (dest);
}

char	*change_shlvl(char *s)
{
	int		nb;
	char	*next;

	nb = ft_atoi(s + 6);
	nb = nb + 1;
	next = ft_print_base(nb, "0123456789");
	next = ft_strjoinn("SHLVL=", next);
	if (!next)
		return (NULL);
	return (next);
}

t_env	*init_env(char **env)
{
	int		i;
	t_env	*new;
	t_env	*head;
	t_env	*tmp;

	i = 0;
	head = NULL;
	tmp = NULL;
	while (env[i])
	{
		if (ft_strncmp(env[i], "SHLVL=", 6) == 0)
			new = new_env(change_shlvl(env[i]), NULL, 1);
		else
			new = new_env(env[i], NULL, 0);
		if (!new)
			error (MALLOC_ERROR, NULL);
		if (!head)
			head = new;
		else
			tmp->next = new;
		tmp = new;
		i++;
	}
	return (head);
}

t_data	*make_env(t_data *t)
{
	char	**env;

	t->env = NULL;
	env = malloc (sizeof(char *) * 4);
	if (!env)
		return (NULL);
	env[0] = getcwd(NULL, 0);
	if (!env[0])
	{
		free (env);
		error(MALLOC_ERROR, t);
	}
	t->pwd = p_strdup(env[0]);
	env[0] = ft_strjoin_fs1("PWD=", env[0], 2, NULL);
	env[1] = "SHLVL=1";
	env[2] = "_=/usr/bin/env";
	env[3] = NULL;
	t->env = init_env(env);
	t->home = "\"";
	t->fd[CDUP] = 1;
	free(env[0]);
	free(env);
	if (!t->env)
		error(MALLOC_ERROR, t);
	return (t);
}
