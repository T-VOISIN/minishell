/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 09:52:12 by niroched          #+#    #+#             */
/*   Updated: 2025/05/07 12:00:24 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static int	p_new_end(t_data *data, char *s, int flag)
{
	t_parse	*end;

	data->p = data->p_init;
	while (data->p_init && data->p->next)
		data->p = data->p->next;
	end = malloc(sizeof(t_parse));
	if (!end)
		return (free_parse(data, MALLOC_ERROR));
	end->str = s;
	end->flag = flag;
	end->next = NULL;
	end->prev = NULL;
	if (!data->p_init)
	{
		data->p_init = end;
		data->p = end;
		return (0);
	}
	else
	{
		end->prev = data->p;
		data->p->next = end;
		data->p = end;
	}
	return (0);
}

static int	parse_space(t_data *data, int *i)
{
	if (!data->p)
		return (1);
	if (data->p->flag < CMD)
	{
		while (data->input[*i] && !ft_isprint(data->input[*i]))
			(*i)++;
		return (0);
	}
	if (!data->input[*i])
		return (0);
	while (data->input[*i] && !ft_isprint(data->input[*i]))
		(*i)++;
	if (data->input[*i] && ft_ischarset("|<>&", data->input[*i]))
		return (0);
	if (data->input[*i] && !ft_isprint(data->input[*i - 1]))
		return (p_new_end(data, p_strdup(" "), EMPTY));
	return (0);
}

static int	node_cmd(t_data *d, int *i)
{
	int		start;

	start = *i;
	if (d->input[*i] && ft_ischarset("<>&|", d->input[*i]))
	{
		if (d->input[*i + 1] && d->input[*i] == d->input[*i + 1])
			(*i) += 2;
		else
			(*i) += 1;
		if (!p_new_end(d, ft_substr(d->input, start, *i - start), CMD))
		{
			def_flag_parse(d->p);
		}
		else
			return (free_parse(d, MALLOC_ERROR));
	}
	else
	{
		while (d->input[*i] && !ft_ischarset("<>&| \'\"", d->input[*i]))
			(*i)++;
		if (p_new_end(d, ft_substr(d->input, start, *i - start), CMD))
			return (free_parse(d, MALLOC_ERROR));
	}
	return (parse_space(d, i));
}

static int	parse_quote(t_data *data, int *i)
{
	char	set;
	int		start;
	int		flag;

	set = data->input[*i];
	flag = QUOTE;
	if (set == '"')
		flag = DOUBLE_QUOTE;
	(*i)++;
	start = *i;
	while (data->input[*i] && data->input[*i] != set)
		(*i)++;
	if (!data->input[*i] || data->input[*i] != set)
	{
		ft_putstr_fdx("syntax error near unexpected token "\
			, 2, &data->input[*i - 1], 1);
		return (free_parse(data, 2));
	}
	if (p_new_end(data, ft_substr(data->input, start, *i - start), flag))
		return (free_parse(data, MALLOC_ERROR));
	(*i)++;
	return (parse_space(data, i));
}

int	ft_parse(t_data *data)
{
	int	i;

	i = 0;
	data->fd[SAVE_OUT] = 0;
	while (data->input[i] && !ft_isprint(data->input[i]))
		i++;
	while (data->input[i])
	{
		if (ft_ischarset("'\"", data->input[i]) == 1)
		{
			data->fd[SAVE_OUT] = parse_quote(data, &i);
			if (data->fd[SAVE_OUT])
				return (data->fd[SAVE_OUT]);
		}
		else
		{
			data->fd[SAVE_OUT] = node_cmd(data, &i);
			if (data->fd[SAVE_OUT])
				return (data->fd[SAVE_OUT]);
		}
	}
	data->fd[SAVE_OUT] = join_all(data);
	if (!data->fd[SAVE_OUT])
		init_heredoc(data);
	return (data->fd[SAVE_OUT]);
}
