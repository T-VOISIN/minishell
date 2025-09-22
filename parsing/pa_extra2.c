/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pa_extra2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 16:05:20 by niroched          #+#    #+#             */
/*   Updated: 2025/05/07 12:00:50 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	check_flag(t_data *d)
{
	int	i;

	i = 0;
	d->p = d->p_init;
	if (d->p->flag <= D_ADD)
		i = 1;
	while (!i && d->p)
	{
		if (d->p->flag < CMD && !d->p->next)
			i = 2;
		else if (d->p->flag < CMD && d->p->next->flag <= D_ADD)
			i = 1;
		d->p = d->p->next;
	}
	if (i == 0)
		return (0);
	if (i == 1)
		ft_putendl_fd("minishell: syntax error near unexpected token `|'", 2);
	if (i == 2)
		ft_putendl_fd(\
			"minishell: syntax error near unexpected token `newline'", 2);
	return (2);
}

int	parse_split_space(t_data *d, int *j)
{
	int		i;
	t_parse	*p;

	i = *j;
	while (d->p->str[*j] && ft_ischarset("\f\t \n\r\v", d->p->str[*j]))
		(*j)++;
	if (i == *j)
		return (1);
	p = malloc(sizeof(t_parse));
	if (!p)
		return (1);
	p->next = d->p->next;
	p->flag = EMPTY;
	p->str = ft_strdup(" ");
	d->p->next = p;
	if (!d->p->str[*j])
	{
		d->p = p;
		return (1);
	}
	d->p = p;
	return (0);
}

static char	*init_f_file(int i, t_data *data)
{
	char	*tmp;
	char	*nb;
	int		fd;

	while (1)
	{
		nb = ft_itoa(i);
		if (!nb)
			error(MALLOC_ERROR, data);
		tmp = ft_strjoin_fs1("/tmp/hereg", nb, 2, data);
		fd = open(tmp, O_CREAT | O_EXCL | O_RDWR, 0600);
		if (fd != -1)
		{
			close (fd);
			return (tmp);
		}
		free(tmp);
		i++;
	}
}

void	init_heredoc(t_data *data)
{
	int	i;

	data->nb_cmd = def_nb_cmd(data);
	i = 0;
	data->file = malloc (sizeof(char *) * (data->nb_cmd + 1));
	if (!data->file)
		error(MALLOC_ERROR, data);
	while (i < data->nb_cmd)
	{
		data->file[i] = init_f_file(0, data);
		i++;
	}
	data->file[i] = NULL;
}
