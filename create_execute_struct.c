/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_execute_struct.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 09:10:48 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/12 16:55:14 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"

void open_files(t_token **token, t_input *input, t_env *env)
{
	if ((*token)->type == APPEND)
	{
		if(input->outfile >= 0)
			close(input->outfile);
		input->outfile = open((*token)->next->value, O_CREAT | O_WRONLY | O_APPEND, 0777);
	}
	else if ((*token)->type == R_OUT)
	{
		if(input->outfile >= 0)
			close(input->outfile);
		input->outfile= open((*token)->next->value, O_WRONLY, 0777);
	}
	else if ((*token)->type == R_IN)
	{
		if(input->infile >= 0)
			close(input->infile);
		input->infile = open((*token)->next->value, O_CREAT | O_TRUNC | O_WRONLY);
	}
	else
	{
		if(input->infile >= 0)
			close(input->infile);
		input->infile = ft_heredoc((*token)->next->value, env);
	}
	(*token) = (*token)->next;
	(*token) = (*token)->next;
	
}
  
void extaract_command(t_cmd **cmd, t_token **data,t_input *input, int *count)
{
	int i;

	i = 0;
	input->cmd = malloc(sizeof(char *) * (*count + 1));
	while(i < *count)
	{
		input->cmd[i++] = ft_strdup((*data)->value);
		(*data) = (*data)->next;
		
	}
	input->cmd[i] = NULL;
	ft_add_back(cmd ,ft_new(input));
	*count = 0;
	
}
void	parse_envirement(t_env **env, char **enve)
{
	int i;
	
	i = 0;
	while (enve[i])
	{
		char **ar = ft_split(enve[i], '=');
		if (!ar)
			break;
		ft_env_addback(env, ft_env_new(ar));
		i++;
	}
}
void	create_execute_struct(t_token **data, t_cmd **cmd, t_env *env)
{
	int count;
	t_token *current;
	t_input *	input;

	current = *data;
	count = 0;
	input = malloc(sizeof(t_input));
	input->infile = -2;
	input->outfile = -2;
	while (1)
	{
		if(current && current->next && current->type != WORD && current->type != PIPE && current->type != IN_QOUTE)
		{
			open_files(&current, input, env);
			if (current && current->next)
				continue;
		}
		if (!current || current->type == PIPE)
		{
			input->env = env;
			extaract_command(cmd, data, input, &count);
			if (!current)
				break;
			if (current->type == PIPE)
			{
				input = malloc(sizeof(t_input));
				input->infile = -2;
				input->outfile = -2;
				current = current->next;
				*data = current;
			}
		}
		count++;
		current = current->next;
	}
}
