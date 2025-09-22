/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_expand.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tvoisin <tvoisin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 16:37:57 by niroched          #+#    #+#             */
/*   Updated: 2025/05/05 14:18:01 by tvoisin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*replace_expand(char *s, char **env, int start, int end)
{
	char	*sub;
	char	*temp;
	char	*expand;

	temp = NULL;
	if (ft_isalpha(s[1]) == 0)
		return (p_strdup(s));
	temp = ft_substr(s, 0, start - 1);
	expand = ft_substr(s, start, end - start);
	sub = char_expand(expand, env);
	free (expand);
	if (sub)
	{
		sub = ft_strjoin_fs1(temp, sub, 3, NULL);
		if (!sub)
			return (NULL);
	}
	if (!s[end])
		return (sub);
	temp = p_strjoin(sub, &s[end]);
	free (sub);
	return (temp);
}

static char	*expand_num(char *s, int start, int x)
{
	char	*retu;
	int		i;

	retu = malloc (sizeof(char) * (ft_strlen(s) - start));
	if (!retu)
		return (NULL);
	i = 0;
	start = start + 1;
	while (s[start])
	{
		retu[i] = s[start];
		i++;
		start++;
	}
	retu[i] = '\0';
	if (x)
		free (s);
	return (retu);
}

static char	*replace_exit(char *s, t_data *d, int x)
{
	char	*nb;

	if (s[1] == '0')
	{
		nb = ft_strdup("it's not 42sh");
		if (!nb)
			return (NULL);
		if (s[2] != '\0')
			nb = ft_strjoin_fs1(nb, s + 2, 1, d);
		if (x)
			free (s);
		return (nb);
	}
	nb = ft_itoa(d->back);
	if (!nb)
		return (NULL);
	if (s[2] != '\0')
		nb = ft_strjoin_fs1(nb, s + 2, 1, d);
	if (x)
		free (s);
	return (nb);
}

char	*putput(char *s, t_data *d, int x)
{
	unsigned int	start;
	unsigned int	end;
	char			*temp;

	start = 0;
	while (s[start] && s[start] != '$')
		start++;
	if (!s[start])
		return (free_strdup(s, x));
	start++;
	if (s[start] && s[start] >= '1' && s[start] <= '9')
		return (expand_num(s, start, x));
	else if (s[start] && (s[start] == '?' || s[start] == '0'))
		return (replace_exit(s, d, x));
	else if (!s[start] || s[start] == ' ')
		return (s);
	end = start;
	while (p_isalnum(s[end]))
		end++;
	temp = replace_expand(s, d->enw, start, end);
	if (x)
		free (s);
	return (temp);
}

char	*put_expand(char *s, t_data *d, int x)
{
	char			*temp;
	char			*temp1;
	char			**expend;
	int				i;

	i = 0;
	if (!s)
		return (NULL);
	temp = NULL;
	expend = ft_new_split(s, '$');
	while (expend[i])
	{
		temp1 = NULL;
		temp1 = putput (expend[i], d, 1);
		if (!temp && temp1)
			temp = ft_strdup(temp1);
		else if (temp && temp1)
			temp = ft_strjoin_fs1(temp, temp1, 1, d);
		free (temp1);
		i++;
	}
	if (x == 1)
		free(s);
	free(expend);
	return (temp);
}
