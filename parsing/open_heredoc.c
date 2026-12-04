/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   open_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 09:14:00 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/04 08:55:54 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	create_tmp_file(int *fd)
{
	int		i;
	char	*path;
	char	*tmp_nbr;

	i = 0;
	while (i < 10000)
	{
		tmp_nbr = ft_itoa(i);
		path = ft_strjoin("/tmp/heredoc_", tmp_nbr);
		free(tmp_nbr);
		if (!path)
			return (-1);
		fd[1] = open(path, O_CREAT | O_EXCL | O_WRONLY, 0777);
		if (fd[1] != -1)
		{
			fd[0] = open(path, O_RDONLY, 0777);
			if (fd[0] == -1)
				return (unlink(path), free(path), close(fd[1]), -1);
			if (unlink(path) == -1)
				return (free(path), close(fd[0]), close(fd[1]), -1);
			return (free(path), 1);
		}
		i++;
	}
	return (free(path), -1);
}

char	*check_and_expand(int flag, char **line, t_env *env)
{
	char	*expanded;

	expanded = NULL;
	if (ft_check(*line, '$') && flag != 1)
	{
		expanded = expand_word(*line, env);
		return (expanded);
	}
	else
		expanded = ft_strdup(*line);
	return (free(*line), expanded);
}

void	print_line(int fd, char *expanded)
{
	ft_putendl_fd(expanded, fd);
	free(expanded);
}

int	ft_heredoc(char *limiter, int flag, t_env *env)
{
	int		fd[2];
	char	*expanded;
	char	*line;

	line = NULL;
	if (create_tmp_file(fd) == -1)
		return (-1);
	signal(SIGINT, handle_signal_heredoc);
	while (1)
	{
		if (g_sig == 2)
			return (ft_close(fd[1]), ft_close(fd[0]), -1);
		line = readline("> ");
		if (!line || ft_strcmp(line, limiter) == 0)
		{
			if (!line)
				ft_putendl_fd("minishell: warning: here-document"
					" delimited by end-of-file instead of delimiter", 1);
			free(line);
			break ;
		}
		expanded = check_and_expand(flag, &line, env);
		print_line(fd[1], expanded);
	}
	return (ft_close(fd[1]), fd[0]);
}
