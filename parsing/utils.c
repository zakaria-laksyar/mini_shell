/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 10:51:16 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/01 11:16:58 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_type(t_token *data)
{
	return (data->type == APPEND
		|| data->type == R_IN
		|| data->type == R_OUT);
}

int	count_word(char const *str, char c)
{
	int	i;
	int	j;
	int	k;

	i = 0;
	j = 0;
	k = 0;
	while (str[i])
	{
		if (str[i] == c)
			k = 0;
		else if (k == 0)
		{
			k = 1;
			j++;
		}
		i++;
	}
	return (j);
}

int	check_ambiguous(t_token *data)
{
	int	k;
	int	c;

	c = 0;
	k = 0;
	while (data)
	{
		if (data->flag == 4)
			k++;
		if (data->flag2 == -1)
			c++;
		data = data->next;
	}
	if (k && !c)
		return (set_status(1, 1),
			ft_putendl_fd("Error : ambiguous redirect", 2), 0);
	return (1);
}

void	init_t_shell(t_shell **shell, char **env)
{
	set_status(0, 1);
	(*shell) = malloc(sizeof(t_shell));
	if (!*shell)
		exit (1);
	(*shell)->cmds = NULL;
	(*shell)->env = set_env(env);
	(*shell)->last_pid = -1;
}

void	count_herdocs(t_token *data)
{
	t_token	*c;
	int		i;

	i = 0;
	c = data;
	while (c)
	{
		if (c->type == HEREDOC)
			i++;
		c = c->next;
	}
	if (i >= 17)
	{
		free_tokens(&data);
		ft_putstr_fd("maximum here-document count exceeded", 2);
		exit (2);
	}
}
