/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/21 10:20:41 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/08 10:47:14 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"

int ft_strlen(const char *str)
{
	if (!str)
		return (0);
    int i;

    i = 0;
    while (str[i])
        i++;
    return (i);
}
char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	s_len;
	size_t	size;
	char	*substr;
	size_t	i;

	if (!s)
		return (NULL);
	s_len = ft_strlen(s);
	if (s_len < start || len == 0)
		return (ft_strdup(""));
	size = len + 1;
	if (s_len - start < len)
		size = s_len - start + 1;
	substr = malloc(size);
	if (!substr)
		return (NULL);
	s += start;
	i = 0;
	while (*s && i < size - 1)
		substr[i++] = *(s++);
	substr[size - 1] = '\0';
	return (substr);
}

char	*ft_strdup(const char *s1)
{
	int		i;
	char	*p;
	size_t	len;

	i = 0;
	len = ft_strlen(s1);
	p = malloc(len + 1);
	if (!p)
		return (NULL);
	while (s1[i])
	{
		p[i] = s1[i];
		i++;
	}
	p[i] = '\0';
	return (p);
}