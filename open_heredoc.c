/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   open_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 09:14:00 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/13 09:45:49 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"


static void	ft_putstr_fd(char *s, int fd)
{
	size_t	i;

	if (!s || fd < 0)
		return ;
	i = 0;
	while (s[i])
	{
		write(fd, &s[i], 1);
		i++;
	}
}

static int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	while (n--)
	{
		if ((unsigned char)*s1 != (unsigned char)*s2 \
			|| *s1 == '\0' || *s2 == '\0')
			return ((unsigned char)*s1 - (unsigned char)*s2);
		s1++;
		s2++;
	}
	return (0);
}
static int	create_tmp_file(void)
{
	int		i;
	int		fd;
	char	*path;

	i = 0;
	while (i < 10000)
	{
		path = ft_strjoin("/tmp/heredoc_", ft_itoa(i));
		if (!path)
			return (-1);
		fd = open(path, O_CREAT | O_EXCL | O_WRONLY, 0777);
		if (fd != -1)
		{
			if (unlink(path) == -1)
				return (close(fd), -1);
			return (fd);
		}
 
	}
	return (-1);
}

static int	check_limiter(char *line, char *limiter)
{
	int	hdl_len;

	hdl_len = ft_strlen(limiter);
	if (ft_strncmp(line, limiter, hdl_len) == 0 && line[hdl_len] == '\n')
		return (1);
	return (0);
}

int	ft_heredoc(char *limiter, t_env *env)
{
	char *str;
	int	fd;
	char	*line;

	fd = create_tmp_file();
	str = NULL;
	while (1)
	{
		ft_putstr_fd("> ", 1);
		line = get_next_line(0);
		if (!line || check_limiter(line, limiter) == 1)
			break ;
		if (ft_check(line))
			line = expand_word(line, env);
		printf("line :%s\n", line);
		ft_putstr_fd(str, fd);
	}
	return (fd);
}
