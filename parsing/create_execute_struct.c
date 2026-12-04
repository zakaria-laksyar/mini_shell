/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_execute_struct.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 09:10:48 by zalaksya          #+#    #+#             */
/*   Updated: 2025/06/26 16:01:03 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	simple_check(t_token *data)
{
	return (data->type == HEREDOC
		|| data->type == APPEND
		|| data->type == R_IN
		|| data->type == R_OUT);
}

int	ft_init(t_input **input)
{
	*input = malloc(sizeof(t_input));
	if (!input)
		return (0);
	(*input)->infile = -2;
	(*input)->outfile = -2;
	(*input)->count = 0;
	return (1);
}

void	simulation(t_input **input, t_token **current, t_token **data)
{
	ft_init(input);
	(*current) = (*current)->next;
	*data = *current;
}

static int	handle_redirections(t_token **current,
		t_input *input, t_token **data)
{
	if (*current && (*current)->next
		&& simple_check(*current))
	{
		open_files(current, input, data);
		return (0);
	}
	return (1);
}

void	create_execute_struct(t_token **data, t_shell **shell)
{
	t_token	*current;
	t_token	*node;
	t_input	*input;

	ft_init(&input);
	current = *data;
	node = *data;
	while (1)
	{
		if (!handle_redirections(&current, input, &node))
			continue ;
		if (!current || current->type == PIPE)
		{
			extaract_command(&(*shell)->cmds, node, input);
			if (!current)
				break ;
			if (current->type == PIPE)
				simulation(&input, &current, &node);
			continue ;
		}
		input->count++;
		current = current->next;
	}
}
