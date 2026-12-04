/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_utils4.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/20 21:18:15 by aessaadi          #+#    #+#             */
/*   Updated: 2025/06/20 21:22:29 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

size_t	parts_count(const char *str, char c)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (*str)
	{
		if (*str != c && i == 0)
		{
			i = 1;
			count++;
		}
		else if (*str == c)
			i = 0;
		str++;
	}
	return (count);
}

size_t	my_partlen(const char *s, char c)
{
	size_t	i;

	i = 0;
	while (s[i] && s[i] != c)
		i++;
	return (i);
}

char	**free_all(char **ptr, size_t count)
{
	size_t	i;

	i = 0;
	while (ptr[i] && i < count)
		free(ptr[i++]);
	free(ptr);
	return (NULL);
}

char	**ft_split(char const *s, char c)
{
	char	**ptr;
	size_t	pi;
	size_t	i;

	if (!s)
		return (NULL);
	i = 0;
	pi = 0;
	ptr = (char **)malloc((parts_count(s, c) + 1) * sizeof(char *));
	if (!ptr)
		return (NULL);
	while (s[i])
	{
		while (s[i] != '\0' && s[i] == c)
			i++;
		if (!s[i])
			break ;
		ptr[pi] = ft_substr(s, i, my_partlen(&s[i], c));
		if (!ptr[pi])
			return (free_all(ptr, pi));
		pi++;
		i += my_partlen(&s[i], c);
	}
	ptr[pi] = NULL;
	return (ptr);
}
