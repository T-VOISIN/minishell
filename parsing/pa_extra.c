/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pa_extra.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/10 13:34:32 by niroched          #+#    #+#             */
/*   Updated: 2025/05/05 15:43:59 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	destroy_dollar(char *s)
{
	int	i;

	if (!s)
		return ;
	i = 0;
	while (s[i])
		i++;
	if (i > 0 && s[i - 1] == '$')
		s[i - 1] = '\0';
}

int	parse_split(t_data *d)
{
	int		i;
	int		j;
	t_parse	*p;
	char	*str;

	i = 0;
	if (!d->p->str)
		return (0);
	str = d->p->str;
	while (str[i] && !ft_ischarset("\f\t \n\r\v", str[i]))
		i++;
	j = i;
	if (parse_split_space(d, &j))
		return (0);
	p = malloc(sizeof(t_parse));
	if (!p)
		return (1);
	p->next = d->p->next;
	d->p->next = p;
	p->flag = CMD;
	p->str = ft_strdup(&str[j]);
	str[i] = '\0';
	d->p = p;
	return (parse_split(d));
}

void	handle_heredoc(t_data *d)
{
	int	i;

	if (!d->p->next)
		return ;
	i = little_join(d->p->next);
	if (i == -1)
	{
		p_del_node(d, 2);
	}
	d->p = d->p->next->next;
}

static void	expand_extra(t_data *d)
{
	char	*temp;

	if (!(d->p && (d->p->flag == CMD || d->p->flag == DOUBLE_QUOTE)))
		return ;
	temp = put_expand(d->p->str, d, 0);
	if (!temp || temp[0] == '\0')
	{
		p_del_node(d, 1);
		free (temp);
	}
	else
	{
		free (d->p->str);
		d->p->str = temp;
		if (d->p->flag == CMD)
			if (parse_split(d))
				parse_close(d, 0);
	}
}

int	extra_parse(t_data *d)
{
	d->p = d->p_init;
	while (d->p)
	{
		if (d->p->flag == HEREDOC)
		{
			handle_heredoc(d);
			if (!d->p)
				break ;
		}
		if (d->p->flag == CMD && d->p->next && d->p->next->flag >= QUOTE)
			destroy_dollar(d->p->str);
		if (!(d->p->flag >= QUOTE && d->p->str[0] == '\0'))
			expand_extra(d);
		if (d->p_init && d->p)
			d->p = d->p->next;
	}
	if (!d->p_init)
	{
		free_cyy(d);
		return (1);
	}
	return (0);
}
