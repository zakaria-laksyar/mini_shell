/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 10:58:49 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/04 08:56:50 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	expand_redirections(t_token *data, t_env *env)
{
	int	before;

	before = 0;
	while (data)
	{
		if (check_type(data) && data->next)
		{
			data = data->next;
			before = ft_strcmp(data->value, "");
			data->value = expanding(&data->value, env);
			if ((!ft_strcmp(data->value, "") && before)
				|| (!ft_check(data->value, '"') && !ft_check(data->value, '\'')
					&& count_word(data->value, ' ') != 1))
				data->flag = 4;
		}
		else if (data->type == HEREDOC && data->next)
		{
			data = data->next;
			data->value = expand_delimeter(data->value);
		}
		data = data->next;
	}
}

void	close_fds(t_token *data)
{
	while (data)
	{
		if (data->next && data->type == HEREDOC)
			ft_close(data->next->heredoc_fd);
		data = data->next;
	}
}

int	open_heredoc(t_token *data, t_shell *shell)
{
	t_token	*node;

	node = data;
	while (node)
	{
		if (node->next && node->type == HEREDOC)
		{
			node->next->heredoc_fd = ft_heredoc(node->next->value,
					node->next->heredoc_flag, shell->env);
			if (g_sig == 2)
				return (close_fds(data), set_status(130, 1), 1);
		}
		node = node->next;
	}
	return (0);
}

int	cheking_creating_execute_struct(t_token	*data, t_shell **shell)
{
	count_herdocs(data);
	expand_redirections(data, (*shell)->env);
	remove_qoutes_from_list(data);
	if (open_heredoc(data, *shell))
		return (free_tokens(&data), 0);
	create_execute_struct(&data, shell);
	check_data((*shell)->cmds);
	if (!check_ambiguous(data))
		return (free_tokens(&data), 0);
	return (free_tokens(&data), 0);
}

void	parsing(char *line, t_shell **shell)
{
	char	*str;
	t_token	*data;

	data = NULL;
	if (!line)
		return ;
	if (!*line)
	{
		free(line);
		return ;
	}
	if (check_syntax(&line))
		return ;
	str = expanding(&line, (*shell)->env);
	if (!*str)
	{
		free(str);
		return ;
	}
	tokenazation(&data, str);
	free(str);
	cheking_creating_execute_struct(data, shell);
}
