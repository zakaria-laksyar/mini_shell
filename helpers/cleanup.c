/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 17:07:01 by aessaadi          #+#    #+#             */
/*   Updated: 2025/07/04 10:13:08 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_cmds(t_cmd	**cmds)
{
	t_cmd	*current;
	t_cmd	*cmd_next;
	int		i;

	current = *cmds;
	while (current)
	{
		if (current->infile > 2)
			ft_close(current->infile);
		if (current->outfile > 2)
			ft_close(current->outfile);
		cmd_next = current->next;
		i = 0;
		free(current->pathname);
		while (current->cmd && current->cmd[i])
			free(current->cmd[i++]);
		free(current->cmd);
		current->cmd = NULL;
		free(current);
		current = cmd_next;
	}
	*cmds = NULL;
}

void	free_shell(t_shell **shell)
{
	t_env	*env;
	t_env	*next_env;

	env = (*shell)->env;
	while (env)
	{
		next_env = env->next;
		free(env->key);
		free(env->value);
		free(env);
		env = next_env;
	}
	(*shell)->env = NULL;
	if ((*shell)->cmds)
		free_cmds(&(*shell)->cmds);
	free(*shell);
	*shell = NULL;
	ft_hpwd(NULL, -1);
}
