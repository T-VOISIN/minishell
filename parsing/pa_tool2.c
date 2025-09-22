/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pa_tool2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/28 17:27:34 by niroched          #+#    #+#             */
/*   Updated: 2025/04/25 11:45:55 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	free_parse(t_data *d, int back)
{
	t_parse	*temp;
	t_parse	*current;
	t_parse	*p;

	free_cyy(d);
	p = d->p_init;
	if (!p)
		return (back);
	current = p;
	while (current)
	{
		temp = current->next;
		if (current->str)
			free (current->str);
		free (current);
		current = temp;
	}
	d->p_init = NULL;
	return (back);
}

void	def_flag_parse(t_parse *p)
{
	if (!ft_ischarset("<>|&", *p->str))
	{
		p->flag = CMD;
		return ;
	}
	if (*p->str == '<')
		p->flag = INFILE;
	else if (*p->str == '>')
		p->flag = NEW_FILE;
	else if (*p->str == '&')
		p->flag = ADD;
	else if (*p->str == '|')
		p->flag = PIPE;
	if (p->str[1] && p->str[1] == *p->str)
		(p->flag)++;
}

int	p_size(t_parse *p)
{
	int	nb;

	if (!p || p->flag < INFILE)
		return (0);
	nb = 0;
	while (p && p->flag >= INFILE)
	{
		nb++;
		p = p->next;
	}
	return (nb);
}

char	**free_array(char **array, int i)
{
	int	x;

	x = 0;
	if (!array)
		return (NULL);
	while (x < i)
	{
		free (array[x]);
		x++;
	}
	free (array);
	return (NULL);
}

char	*char_expand(char *name, char **env)
{
	int	i;

	if (!env || !name || !*name)
		return (NULL);
	while (*env && **env)
	{
		i = 0;
		while (name[i] && (*env)[i] && name[i] == (*env)[i])
			i++;
		if (name[i] == '\0' && (*env)[i] == '=')
			return (p_strdup(&(*env)[i + 1]));
		env++;
	}
	return (p_strdup(""));
}
