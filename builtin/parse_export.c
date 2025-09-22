/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_export.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 12:09:30 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/07 12:21:14 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static int	egal_flag(char *s, int flag)
{
	if (flag == DOUBLE_QUOTE || flag == QUOTE)
		return (1);
	if (s && s[ft_strlen(s)] == '=')
		return (1);
	return (0);
}

static char	*expand_export(t_parse	*p, t_data	*d)
{
	char	*ret;

	if (p->flag == CMD && p->next && p->next->flag >= QUOTE)
		destroy_dollar(p->str);
	if ((p->flag == CMD || p->flag == DOUBLE_QUOTE) && p->str[0] != '\0')
	{
		ret = put_expand(p->str, d, 0);
		if (!ret || ret[0] == '\0')
		{
			free(ret);
			return (p_strdup(""));
		}
	}
	else
		return (p_strdup(p->str));
	return (ret);
}

static char	**bucle_parse_export(t_parse *p, t_data *d, char **dest, int i)
{
	while (p && p->flag && p->flag >= CMD)
	{
		while (p && p->flag != EMPTY && p->flag >= CMD)
		{
			d->cmd = expand_export (p, d);
			d->fd[SAVE_OUT] = egal_flag(dest[i], p->flag);
			dest[i] = ft_strjoin_fs1(dest[i], d->cmd, 1, d);
			if (d->cmd && d->cmd[0] != '\0' && d->fd[SAVE_OUT] == 0)
				dest = enlarge_tab(dest, i);
			i = size_env(dest) - 1;
			free (d->cmd);
			if (p->next == NULL)
				break ;
			p = p->next;
		}
		if (dest[i] != NULL && dest[0][0] != '\0')
			i++;
		if (p->next == NULL || p->flag < CMD)
			break ;
		p = p->next;
	}
	dest[i] = NULL;
	return (dest);
}

char	**parse_export(t_parse *p, t_data *d)
{
	char	**dest;
	int		i;
	t_parse	*q;

	dest = ft_calloc (sizeof(char *), (size_env(d->cmd_e) + 1));
	if (!dest)
		return (NULL);
	q = p;
	while (q && q->flag == EMPTY)
		q = q->next;
	i = 0;
	dest = bucle_parse_export(q, d, dest, i);
	return (dest);
}
