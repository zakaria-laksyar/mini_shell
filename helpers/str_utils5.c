/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_utils5.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/20 21:18:21 by aessaadi          #+#    #+#             */
/*   Updated: 2025/07/05 18:38:10 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	s1_slen;
	size_t	i;

	if (!s1)
		return (NULL);
	if (!set)
		return (ft_strdup(s1));
	i = 0;
	while (s1[i] && ft_strchr(set, (int)s1[i]))
		i++;
	s1_slen = ft_strlen(s1);
	if (i == s1_slen)
		return (ft_strdup(""));
	while (s1[s1_slen - 1] && ft_strchr(set, (int)s1[s1_slen - 1]))
		s1_slen--;
	return (ft_substr(s1, i, s1_slen - i));
}

char	*ft_strndup(char const *str, size_t len)
{
	size_t	i;
	char	*p;

	if (!len || !str)
		return (NULL);
	i = 0;
	p = malloc(len + 1);
	if (!p)
		return (NULL);
	while (i < len)
	{
		p[i] = str[i];
		i++;
	}
	p[i] = '\0';
	return (p);
}

int	open_file(char *filename, int flag)
{
	int	fd;

	if (!ft_strcmp(filename, "/dev/stdout"))
		fd = 1;
	else if (!ft_strcmp(filename, "/dev/stdin"))
		fd = 0;
	else if (flag == 1)
		fd = open(filename, O_RDONLY);
	else if (flag == 2)
		fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	else if (flag == 3)
		fd = open(filename, O_CREAT | O_WRONLY | O_APPEND, 0777);
	else
		fd = -1;
	return (fd);
}
