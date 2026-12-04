/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 13:25:02 by aessaadi          #+#    #+#             */
/*   Updated: 2025/07/04 20:23:45 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_env	*get_env(t_env *env, char *key, int create)
{
	t_env	*last;
	t_env	*new;
	char	*newkey;

	while (env)
	{
		last = env;
		if (ft_strcmp(key, env->key) == 0)
			return (env);
		env = env->next;
	}
	if (create == 1)
	{
		newkey = ft_strdup(key);
		if (!newkey)
			return (NULL);
		new = new_env(newkey, NULL);
		if (!new)
			return (free(newkey), NULL);
		last->next = new;
		return (new);
	}
	return (NULL);
}

void	ft_unset_env(char *key, t_env **env)
{
	t_env	*current;
	t_env	*prev;

	if (!key || !env || !*env)
		return ;
	current = *env;
	prev = NULL;
	while (current)
	{
		if (ft_strcmp(current->key, key) == 0)
		{
			if (prev)
				prev->next = current->next;
			else
				*env = current->next;
			free(current->key);
			free(current->value);
			free(current);
			return ;
		}
		prev = current;
		current = current->next;
	}
}

int	ft_unset(char **args, t_env **env)
{
	int	i;

	if (!args || !args[1])
		return (0);
	i = 1;
	while (args[i])
	{
		ft_unset_env(args[i], env);
		i++;
	}
	return (0);
}

int	ft_env(t_env *env)
{
	t_env	*current;

	current = env;
	while (current)
	{
		if (current->value)
		{
			ft_putstr_fd(current->key, 1);
			ft_putstr_fd("=", 1);
			ft_putendl_fd(current->value, 1);
		}
		current = current->next;
	}
	return (0);
}

t_env	*cd_special_paths(char *key, t_env *env)
{
	t_env	*node;

	node = NULL;
	if (key && !ft_strcmp(key, "-"))
	{
		node = get_env(env, "OLDPWD", 0);
		if (!node || !node->value)
			return (ft_putendl_fd("minishell: cd: OLDPWD not set", 2), NULL);
	}
	else
	{
		node = get_env(env, "HOME", 0);
		if (!node || !node->value)
			return (ft_putendl_fd("minishell: cd: HOME not set", 2), NULL);
	}
	return (node);
}
