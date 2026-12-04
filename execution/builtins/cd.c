/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 18:12:05 by aessaadi          #+#    #+#             */
/*   Updated: 2025/07/04 21:12:04 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*set_pwd(char *op_v, char *to_change)
{
	char	*new_pwd;
	char	*tmp;

	if (!op_v)
		return (NULL);
	if (op_v[ft_strlen(op_v) - 1] != '/')
		tmp = ft_strjoin(op_v, "/");
	else
		tmp = ft_strjoin(op_v, NULL);
	new_pwd = ft_strjoin(tmp, to_change);
	if (tmp)
		free(tmp);
	ft_putendl_fd("cd: error retrieving current directory: getcwd: "
		"cannot access parent "
		"directories: No such file or directory", 2);
	return (new_pwd);
}

int	check_slash(char **newpwd)
{
	char	*tmp;

	if (ft_strrchr(*newpwd, '/') && ft_strrchr(*newpwd, '/') != *newpwd)
	{
		tmp = ft_substr(*newpwd, 0, ft_strrchr(*newpwd, '/') - *newpwd);
		free(*newpwd);
		*newpwd = tmp;
		return (1);
	}
	else
	{
		free(*newpwd);
		*newpwd = ft_strdup("/");
		return (0);
	}
}

int	set_newpwd(char **to_cng, char *pwd)
{
	char	*chge;
	char	*newpwd;
	char	*prnt;

	chge = *to_cng;
	newpwd = ft_strdup(pwd);
	if (!newpwd)
		return (-2);
	prnt = ft_substr(newpwd, 0, ft_strrchr(newpwd, '/') - newpwd);
	if (prnt && access(prnt, X_OK) == -1)
		return (err_prmsn("cd", *to_cng), free(prnt),
			free(newpwd), set_status(1, 1), -2);
	free(prnt);
	while (ft_strncmp(chge, "..", 2) == 0)
	{
		if (check_slash(&newpwd) == 0)
			break ;
		if (chge[2] == '/')
			chge += 3;
		else
			chge += 2;
	}
	return (free(*to_cng), *to_cng = newpwd, chdir(*to_cng));
}

int	try_cd(char **args, t_env *env, char **to_cng)
{
	t_env	*node;
	int		chge;

	if (!args || !args[0])
		return (-2);
	if (args[1] && args[2])
		return (ft_putstr_fd("cd: too many arguments\n", 2), -2);
	if (!args[1] || !ft_strcmp(args[1], "--") || !ft_strcmp(args[1], "~")
		|| !ft_strcmp(args[1], "-"))
	{
		node = cd_special_paths(args[1], env);
		if (!node)
			return (-2);
		*to_cng = ft_strdup(node->value);
	}
	else
		*to_cng = ft_strdup(args[1]);
	chge = chdir(*to_cng);
	if (chge == -1 && ft_strncmp(*to_cng, "..", 2) == 0)
		chge = set_newpwd(to_cng, ft_hpwd(NULL, 1));
	return (chge);
}

int	ft_cd(char **args, t_env *env)
{
	t_env	*old_pwd;
	t_env	*pwd;
	char	*path;
	int		try;

	path = NULL;
	try = try_cd(args, env, &path);
	if (try < -1)
		return (free(path), set_status(1, 1), 1);
	else if (try == -1 && access(path, F_OK) == -1)
		return (err_no_file_dir("cd", path), free(path), set_status(1, 1), 1);
	else if (try == -1 && access(path, X_OK) == -1)
		return (err_prmsn("cd", path), free(path), set_status(1, 1), 1);
	pwd = get_env(env, "PWD", 1);
	old_pwd = get_env(env, "OLDPWD", 1);
	if (!old_pwd || !pwd)
		return (free(path), -1);
	free(old_pwd->value);
	old_pwd->value = ft_strdup(ft_hpwd(NULL, 1));
	free(pwd->value);
	pwd->value = getcwd(NULL, 0);
	if (!pwd->value)
		pwd->value = set_pwd(old_pwd->value, path);
	return (ft_hpwd(pwd->value, 0), free(path), 0);
}
