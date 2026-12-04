/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_utils2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/20 21:18:26 by aessaadi          #+#    #+#             */
/*   Updated: 2025/06/20 21:23:01 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize)
{
	size_t	i;

	i = 0;
	if (dstsize > 0)
	{
		while (src[i] && i < dstsize - 1)
		{
			dst[i] = src[i];
			i++;
		}
		dst[i] = '\0';
	}
	return (ft_strlen(src));
}

char	*ft_strchr(const char *s, int c)
{
	char	ch;

	if (!s)
		return (NULL);
	ch = (char) c;
	while (*s)
	{
		if (*s == ch)
			return ((char *)s);
		s++;
	}
	if (ch == '\0')
		return ((char *)s);
	return (NULL);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	s_len;
	size_t	size;
	char	*substr;

	if (!s)
		return (NULL);
	s_len = ft_strlen(s);
	if (s_len < start || len == 0)
		return (ft_strdup(""));
	size = len + 1;
	if (s_len - start < len)
		size = s_len - start + 1;
	substr = malloc((size) * sizeof(char));
	if (!substr)
		return (NULL);
	s += start;
	ft_strlcpy(substr, s, size);
	return (substr);
}

void	free_ar(char **ar)
{
	size_t	i;

	if (!ar)
		return ;
	i = 0;
	while (ar[i])
		free(ar[i++]);
	free(ar);
	ar = NULL;
}

int	ft_atoi(const char *str)
{
	long	nb;
	int		sign;

	sign = 1;
	nb = 0;
	while (*str == ' ' || (*str >= 9 && *str <= 13))
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	while (ft_isdigit(*str))
	{
		if (nb > LONG_MAX / 10 || ((nb == LONG_MAX / 10) && *str > '7'))
			return (-1 * (sign != -1));
		nb = nb * 10 + (*str - '0');
		str++;
	}
	return (nb * sign);
}
