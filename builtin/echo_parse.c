/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo_parse.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 09:02:09 by tvoisin           #+#    #+#             */
/*   Updated: 2025/05/07 10:04:29 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static char	*utl_split(char	*s, int ind, t_data *d)
{
	int		start;
	char	**tmp;
	char	*dest;

	start = 0;
	dest = NULL;
	tmp = ft_split(s, ' ');
	if (s[0] == ' ' && (ind == 1 || ind == 3))
		dest = p_strdup(" ");
	while (start < (size_env(tmp) - 1))
	{
		if (dest == NULL)
			dest = p_strdup(tmp[start]);
		else
			dest = ft_strjoin_fs1(dest, tmp[start], 1, d);
		dest = ft_strjoin_fs1(dest, " ", 1, d);
		start++;
	}
	dest = ft_strjoin_fs1(dest, tmp[start], 1, d);
	if (s[ft_strlen(s) - 1] == ' ' && (ind == 2 || ind == 3))
		dest = ft_strjoin_fs1(dest, " ", 1, d);
	tmp = free_array(tmp, size_env(tmp));
	free (s);
	return (dest);
}

static int	init_flag(t_parse *prev, t_parse *next)
{
	int	ind;

	ind = 0;
	if (prev && prev->flag != EMPTY && prev->flag > INFILE)
		ind += 1;
	if (next && next->flag != EMPTY && next->flag > INFILE)
		ind += 2;
	return (ind);
}

static char	*ultime_expand(t_parse	*p, t_data	*d)
{
	char	*ret;
	int		ind;

	if ((p->flag == CMD || p->flag == DOUBLE_QUOTE) && p->str[0] != '\0')
	{
		ret = put_expand(p->str, d, 0);
		if ((!ret || ret[0] == '\0') && p->flag == DOUBLE_QUOTE)
		{
			free(ret);
			return (p_strdup(""));
		}
		if (p->flag == CMD)
		{
			if (ret[0] == '\0')
			{
				free (ret);
				return (NULL);
			}
			ind = init_flag(p->prev, p->next);
			ret = utl_split(ret, ind, d);
		}
	}
	else
		return (p_strdup(p->str));
	return (ret);
}

static char	**bucl_parse(t_parse *p, t_data *d, char **dest, int i)
{
	char	*tmp;

	while (p && p->flag && p->flag >= CMD)
	{
		while (p && p->flag != EMPTY && p->flag >= CMD)
		{
			if (p->flag == CMD && p->next && p->next->flag >= QUOTE)
				destroy_dollar(p->str);
			tmp = ultime_expand(p, d);
			if (tmp != NULL)
				dest[i] = ft_strjoin_fs1(dest[i], tmp, 3, d);
			if (p->next == NULL)
				break ;
			p = p->next;
		}
		if (dest[i] != NULL && dest[0][0] != '\0' )
			i++;
		if (p->next == NULL || p->flag < CMD)
			break ;
		p = p->next;
	}
	dest[i] = NULL;
	return (dest);
}

char	**parse_echo(t_parse *p, t_data *d)
{
	char	**dest;
	int		i;
	t_parse	*q;

	dest = ft_calloc (sizeof(char *), (size_env(d->cmd_e) + 2));
	if (!dest)
		return (NULL);
	q = p;
	while (q && q->flag == EMPTY)
		q = q->next;
	i = 0;
	return (bucl_parse(q, d, dest, i));
}
