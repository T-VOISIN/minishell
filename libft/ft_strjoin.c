/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/06 18:03:11 by niroched          #+#    #+#             */
/*   Updated: 2025/05/05 14:46:54 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	i;
	size_t	j;
	char	*str;

	if (!s1 || !s2)
		return (NULL);
	str = malloc (sizeof(char) * (ft_strlen(s1) + ft_strlen (s2) + 1));
	if (!str)
		return (NULL);
	i = 0;
	j = 0;
	while (s1[i])
	{
		str[i] = s1[i];
		i++;
	}
	while (s2[j])
	{
		str[i + j] = s2[j];
		j++;
	}
	str[i + j] = '\0';
	return (str);
}

char	*force_join(char const *s1, char const *s2)
{
	if (!s1 && !s2)
		return (ft_strdup(""));
	if (!s1)
		return (ft_strdup(s2));
	if (!s2)
		return (ft_strdup(s1));
	return (ft_strjoin(s1, s2));
}

void	ft_putstr3(char *s1, char *s2, char *s3, int fd)
{
	char	*temp;
	char	*temp1;
	char	*temp2;

	if (fd == STDIN_FILENO)
		return ;
	if (fd < 0)
	{
		temp2 = force_join(s3, "\n");
		fd = -fd;
	}
	else if (!s3)
		temp2 = ft_strdup("");
	else
		temp2 = ft_strdup(s3);
	temp1 = force_join(s1, s2);
	temp = force_join(temp1, temp2);
	if (temp)
		ft_putstr_fd(temp, fd);
	free (temp);
	free (temp1);
	free (temp2);
}
