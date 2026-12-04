/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 09:37:37 by aessaadi          #+#    #+#             */
/*   Updated: 2025/07/04 12:00:29 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_env	*new_env(char *key, char *value)
{
	t_env	*new;

	if (!key)
		return (free(value), NULL);
	new = malloc(sizeof(t_env));
	if (!new)
		return (free(key), free(value), NULL);
	new->sid = 0;
	new->flag = 0;
	new->key = key;
	new->value = value;
	new->next = NULL;
	return (new);
}

void	ft_update_env(t_env **envhead, char *key, char *value)
{
	t_env	*node;
	t_env	*new;

	if (!key)
	{
		free(value);
		return ;
	}
	if (!key || !envhead)
		return ;
	if (!*envhead)
	{
		new = new_env(key, value);
		if (!new)
			return ;
		*envhead = new;
		return ;
	}
	node = get_env_to_save(envhead, key);
	if (!node)
		return ;
	free(node->value);
	node->value = value;
}

char	*ft_get_var(char *key, t_env *head)
{
	t_env	*env;

	env = head;
	while (env)
	{
		if (ft_strcmp(env->key, key) == 0)
			return (env->value);
		env = env->next;
	}
	return (NULL);
}

t_env	*get_env_to_save(t_env **envhead, char *key)
{
	t_env	*node;
	t_env	*new;

	node = *envhead;
	while (node)
	{
		if (ft_strcmp(node->key, key) == 0)
			return (free(key), node);
		node = node->next;
	}
	new = new_env(key, NULL);
	if (!new)
		return (NULL);
	node = *envhead;
	while (node && node->next != NULL)
		node = node->next;
	node->next = new;
	node = node->next;
	return (node);
}

char	*shell_level(char *oldvalue)
{
	char	*value;
	int		sh_lv;

	if (!oldvalue)
		sh_lv = 0;
	else
	{
		sh_lv = ft_atoi(oldvalue);
		free(oldvalue);
	}
	if (sh_lv >= 999)
	{
		ft_putendl_fd("warning: shell level (1000) too high, resetting to 1",
			2);
		sh_lv = 0;
	}
	sh_lv += 1;
	value = ft_itoa(sh_lv);
	return (value);
}
