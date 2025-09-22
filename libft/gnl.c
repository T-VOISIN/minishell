/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gnl.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/24 16:46:10 by niroched          #+#    #+#             */
/*   Updated: 2025/04/08 10:12:14 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <fcntl.h>

static int	def_len(t_list *l, char *n)
{
	int		len;
	char	*s;

	len = 0;
	while (l->next)
	{
		len += l->size;
		l = l->next;
	}
	s = (char *) l->content;
	while (s++ && *s != '\n')
		len++;
	if (!len)
		return (0);
	return (len + 2);
}

static char	*join_gnl(t_list *l, char *n)
{
	char	*temp;
	char	*t;

	temp = malloc(sizeof(char) * (def_len(l, n)));
	if (!temp)
		return (NULL);
	while (l)
	{
		t = (char *)l->content;
		while (*t && *t != '\n')
		{
			*temp = *t;
			temp++;
			t++;
		}
		l = l->next;
	}
	*temp = '\n';
	*(temp + 1) = '\0';
	end_list(l, n);
	return (temp);
}

static char	*end_list(t_list *l, char *n)
{
	t_list	*temp;
	char	*s;

	while (l->next)
	{
		temp = l;
		free (temp->content);
		free (temp);
		l = l->next;
	}
	s = (char *) l->content;
	if (n)
	{
		while (*n)
		{
			*s = *n;
			n++;
			s++;
		}
	}
	*s = '\0';
	free (l);
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*buf[BUFFER_SIZE + 1];
	t_list		*l;
	t_list		*temp;
	char		*s;

	if (fd < 0)
		return (NULL);
	l = ft_lstnew(buf);
	if (!l)
		return (NULL);
	s = ft_memchr(buf, '\n', BUFFER_SIZE);
	while (!s && l->size == BUFFER_SIZE)
	{
		temp = l;
		ft_lstadd_front(&l, ft_lstnew(s));
		if (!l)
			return (end_list(temp, s));
		l->size = read(fd, l->content, BUFFER_SIZE);
		l->content = ft_substr((char *)l->content, 0, l->size);
		if (!l->content)
			return (end_list(l, s));
		s = ft_memchr(l->content, '\n', l->size);
	}
	return (join_gnl(l, s));
}
