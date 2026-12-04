/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 17:04:54 by aessaadi          #+#    #+#             */
/*   Updated: 2025/07/04 20:59:21 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_path(char *cmd)
{
	int	ispath;
	int	i;

	i = 0;
	ispath = 0;
	while (cmd && cmd[i])
	{
		if (cmd[i] == '/')
		{
			ispath = 1;
			break ;
		}
		i++;
	}
	return (ispath);
}

char	*check_path(char *cmd)
{
	if (access(cmd, F_OK) != 0)
	{
		set_status(127, 1);
		return (err_no_file_dir("minishell", cmd), NULL);
	}
	if (access(cmd, X_OK) != 0)
	{
		set_status(126, 1);
		return (err_prmsn("minishell", cmd), NULL);
	}
	return (ft_strdup(cmd));
}

int	check_isdir(char *cmd)
{
	DIR	*isdir;

	if (!cmd[0] || ft_strcmp(cmd, "..") == 0)
		return (err_nocmd("minishell", cmd), 1);
	if (ft_strcmp(cmd, ".") == 0)
	{
		ft_putendl_fd("minishell: .: filename argument required", 2);
		return (set_status(2, 1), 1);
	}
	isdir = opendir(cmd);
	if (isdir)
	{
		set_status(126, 1);
		closedir(isdir);
		return (err_generic("minishell", cmd, "Is a directory"), 1);
	}
	return (0);
}

char	*get_pathname(char *cmd, char **paths)
{
	int		i;
	char	*path;
	char	*dir;
	int		ispath;

	if (!cmd)
		return (NULL);
	if (check_isdir(cmd) == 1)
		return (NULL);
	ispath = is_path(cmd);
	if (ispath == 1 || !paths)
		return (check_path(cmd));
	i = 0;
	while (paths[i])
	{
		dir = ft_strjoin(paths[i++], "/");
		path = ft_strjoin(dir, cmd);
		if (access(path, F_OK) == 0 && access(path, X_OK) == 0)
			return (free(dir), path);
		else if (access(path, F_OK) == 0 && access(path, X_OK) != 0)
			return (err_prmsn("minishell", cmd),
				free(dir), free(path), set_status(126, 1), NULL);
		(free(dir), free(path));
	}
	return (err_nocmd("minishell", cmd), set_status(127, 1), NULL);
}
