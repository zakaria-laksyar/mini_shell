/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 09:26:29 by zalaksya          #+#    #+#             */
/*   Updated: 2025/06/26 16:39:39 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	check_redirections(t_token *data, int *k)
{
	if (data->next
		&& ((data->type == PIPE && data->next->type == PIPE)
			|| (data->type == HEREDOC
				&& data->next->type == R_IN)
			|| (data->type == HEREDOC
				&& data->next->type == APPEND)
			|| (data->type == APPEND
				&& data->next->type == R_OUT)
			|| (data->type == HEREDOC
				&& data->next->type == PIPE)
			|| (data->type == R_OUT
				&& data->next->type == PIPE)
			|| (data->type == APPEND
				&& data->next->type == PIPE)
			|| (data->type == R_OUT
				&& data->next->type == R_IN)
			|| (data->type == APPEND
				&& (data->next->type == APPEND
					|| data->next->type == R_IN))))
		(*k)++;
	if (!data->next && data->type == HEREDOC)
		(*k)++;
}

static void	check_pipe_syntax(t_token *data, int *k)
{
	if (data->type == PIPE && (!data->prev || !data->next))
		(*k)++;
	if (data->next && data->type == PIPE
		&& data->next->type == PIPE)
		(*k)++;
}

static void	check_redirect_syntax(t_token *data, int *k)
{
	if (data->next && ((data->type == R_IN
				&& data->next->type == PIPE)
			|| (data->type == HEREDOC
				&& data->next->type == HEREDOC)
			|| (data->type == R_IN
				&& data->next->type == R_IN)
			|| (data->type == R_OUT
				&& data->next->type == R_OUT)
			|| (data->type == R_IN
				&& data->next->type == R_OUT)))
		(*k)++;
	if (!data->next && (data->type == R_OUT
			|| data->type == R_IN || data->type == APPEND))
		(*k)++;
}

int	check_syntax(char **line)
{
	int		k;
	t_token	*data;
	t_token	*node;

	data = NULL;
	k = 0;
	if (!tokenazation(&data, *line))
		return (free_tokens(&data), free(*line),
			ft_putstr_fd("syntax error\n", 2), 1);
	node = data;
	while (node)
	{
		check_redirections(node, &k);
		check_redirect_syntax(node, &k);
		check_pipe_syntax(node, &k);
		node = node->next;
	}
	free_tokens(&data);
	if (k)
		return (free(*line), ft_putstr_fd("syntax error\n", 2),
			set_status(2, 1), 1);
	return (0);
}
