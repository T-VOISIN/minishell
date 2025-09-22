/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 14:48:26 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/07 12:03:07 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	unlink_file(t_data *data)
{
	int	i;

	if (!data->file)
		return ;
	i = 0;
	while (data->file[i])
	{
		unlink (data->file[i]);
		free (data->file[i]);
		i++;
	}
	free (data->file);
	data->file = NULL;
}

int	get_env(char *str, t_env **t)
{
	t_env	*temp;

	temp = *t;
	while (temp)
	{
		if (ft_strncmp(str, temp->name, ft_strlen(str)) == 0
			&& (temp->name[ft_strlen(str)] == '='
				|| temp->name[ft_strlen(str)] == '\0'))
			return (0);
		temp = temp->next;
	}
	return (1);
}

void	free_env_list(t_env *head)
{
	t_env	*tmp;

	while (head)
	{
		tmp = head->next;
		free(head->name);
		free(head);
		head = tmp;
	}
}

void	free_end(t_data *t)
{
	if (t->enw)
		t->enw = free_array(t->enw, size_env(t->enw));
	if (t->env)
		free_env_list(t->env);
	if (t->pwd)
		free(t->pwd);
	parse_close(t, 0);
	if (t->input)
		free(t->input);
	free(t);
	rl_clear_history();
}

char	*ft_strncpy(const char *src, size_t size)
{
	size_t		i;
	char		*dest;

	if (!src)
		return (NULL);
	if (ft_strlen(src) < size)
		size = ft_strlen(src);
	dest = malloc (sizeof(char) * (size + 1));
	if (!dest)
		return (NULL);
	i = 0;
	while (src[i] && i < size)
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}
