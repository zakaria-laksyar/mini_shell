/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_environment.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 14:36:23 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/04 16:19:50 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	**get_paths(t_shell *shell)
{
	t_env	*env;
	char	**paths;

	paths = NULL;
	if (!shell || !shell->env)
		return (NULL);
	env = shell->env;
	while (env)
	{
		if (ft_strcmp(env->key, "PATH") == 0)
		{
			paths = ft_split(env->value, ':');
			break ;
		}
		env = env->next;
	}
	return (paths);
}

void	ft_append_env(t_env **envhead, char *key, char *value)
{
	t_env	*last;
	t_env	*new;

	if (!key || !envhead)
		return ;
	new = new_env(key, value);
	if (!new)
		return ;
	if (!*envhead)
	{
		*envhead = new;
		return ;
	}
	last = *envhead;
	while (last && last->next != NULL)
		last = last->next;
	last->next = new;
}

void	apply_envs(t_env **env, int envs[4])
{
	char	*value;

	if (envs[0] == 0)
	{
		value = getcwd(NULL, 0);
		ft_hpwd(value, 0);
		ft_append_env(env, ft_strdup("PWD"), value);
	}
	if (envs[1] == 0)
		ft_append_env(env, ft_strdup("OLDPWD"), NULL);
	if (envs[2] == 0)
		ft_append_env(env, ft_strdup("SHLVL"), shell_level(ft_strdup("0")));
	if (envs[3] == 0)
		ft_append_env(env, ft_strdup("PATH"), ft_strdup("/usr/local/sbin:"
				"/usr/local/bin:""/usr/sbin:/usr/bin:/sbin:/bin"));
	if (envs[4] == 0)
		ft_append_env(env, ft_strdup("_"), NULL);
}

void	check_envs(t_env **env)
{
	t_env	*tmp;
	int		envs[5];

	tmp = *env;
	envs[0] = 0;
	envs[1] = 0;
	envs[2] = 0;
	envs[3] = 0;
	envs[4] = 0;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, "PWD") == 0)
			envs[0]++;
		if (ft_strcmp(tmp->key, "OLDPWD") == 0)
			envs[1]++;
		if (ft_strcmp(tmp->key, "SHLVL") == 0)
			envs[2]++;
		if (ft_strcmp(tmp->key, "PATH") == 0)
			envs[3]++;
		if (ft_strcmp(tmp->key, "_") == 0)
			envs[4]++;
		tmp = tmp->next;
	}
	apply_envs(env, envs);
}

t_env	*set_env(char **envp)
{
	t_env	*env;
	int		i;
	char	*key;
	char	*value;

	i = 0;
	env = NULL;
	while (envp && envp[i])
	{
		value = ft_strdup(ft_strchr(envp[i], '=') + 1);
		key = ft_substr(envp[i], 0, ft_strchr(envp[i], '=') - envp[i]);
		if (!key)
			return (free(value), NULL);
		if (ft_strcmp("SHLVL", key) == 0)
			value = shell_level(value);
		ft_append_env(&env, key, value);
		if (ft_strcmp(key, "PWD") == 0)
			ft_hpwd(value, 0);
		i++;
	}
	return (check_envs(&env), env);
}
