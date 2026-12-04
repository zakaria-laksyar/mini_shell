/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_list.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 10:09:10 by zalaksya          #+#    #+#             */
/*   Updated: 2025/06/12 13:10:13 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_node(t_token **token)
{
	t_token	*to_free;

	if (!token || !*token)
		return ;
	to_free = *token;
	if (to_free->prev)
		to_free->prev->next = to_free->next;
	if (to_free->next)
		to_free->next->prev = to_free->prev;
	if (*token == to_free)
		*token = to_free->next;
	free(to_free->value);
	free(to_free);
}

void	free_tokens(t_token **data)
{
	if (!*data)
		return ;
	while (*data)
	{
		free_node(data);
		if (!*data)
			break ;
	}
}

void	free_comand(t_cmd *data)
{
	t_cmd	*to_free;

	if (!data)
		return ;
	while (data)
	{
		to_free = data;
		data = data->next;
		free_ar(to_free->cmd);
		free(to_free);
		if (!data)
			break ;
	}
}

void	free_env(t_env **env)
{
	t_env	*to_free;

	if (!env || !*env)
		return ;
	to_free = *env;
	(*env) = (*env)->next;
	free(to_free->value);
	free(to_free->key);
	free(to_free);
}

void	free_evirement(t_env *data)
{
	while (data)
	{
		free_env(&data);
		if (!data)
			break ;
	}
}
