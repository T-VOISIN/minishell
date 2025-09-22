/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_gnl_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niroched <niroched@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 15:07:55 by niroched          #+#    #+#             */
/*   Updated: 2025/01/16 15:07:56 by niroched         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_strcpy_gnl(char *dest, char *src)
{
	int	i;

	i = 0;
	while (src[i])
	{
		dest[i] = src[i];
		src[i] = '\0';
		i++;
	}
	dest[i] = '\0';
	return (i);
}

int	ft_strlen_gnl(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*ft_add_n(char *str, int len)
{
	char	*temp;

	temp = malloc (sizeof(char) * (len + 2));
	if (!temp)
	{
		free (str);
		return (NULL);
	}
	ft_strcpy_gnl(temp, str);
	temp[len] = '\n';
	temp[len + 1] = '\0';
	free (str);
	return (temp);
}
