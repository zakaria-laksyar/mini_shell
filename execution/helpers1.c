/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers1.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 17:04:54 by aessaadi          #+#    #+#             */
/*   Updated: 2025/07/05 14:01:09 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	count_envs(t_env *env)
{
	t_env	*current;
	int		count;

	count = 0;
	current = env;
	while (current)
	{
		count++;
		current = current->next;
	}
	return (count);
}

char	**get_envs(t_env *env)
{
	char	**envp;
	t_env	*current;
	int		i;
	int		count;
	char	*tmp;

	i = 0;
	count = count_envs(env);
	envp = malloc((count + 1) * sizeof(char *));
	if (!envp)
		return (NULL);
	envp[count] = NULL;
	current = env;
	while (current)
	{
		tmp = ft_strjoin(current->key, "=");
		envp[i++] = ft_strjoin(tmp, current->value);
		free(tmp);
		current = current->next;
	}
	return (envp);
}

void	ft_close(int fd)
{
	if (fd > 2)
		close(fd);
}

void	ft_close_fds(t_cmd *cmdhead)
{
	while (cmdhead)
	{
		ft_close(cmdhead->infile);
		ft_close(cmdhead->outfile);
		cmdhead = cmdhead->next;
	}
}
