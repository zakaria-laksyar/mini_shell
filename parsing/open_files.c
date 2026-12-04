/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   open_files.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 18:32:42 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/05 13:56:25 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	open_append(t_token **token, t_input *input)
{
	if ((*token)->next->flag == 4)
	{
		ft_close(input->outfile);
		ft_close(input->infile);
		input->outfile = -1;
		input->infile = -1;
	}
	if (input->infile == -1 || input->outfile == -1)
		return (0);
	if (input->outfile >= 0)
		ft_close(input->outfile);
	if (access((*token)->next->value, F_OK) == 0
		&& access((*token)->next->value, W_OK) == -1)
		return (err_prmsn("minishell", (*token)->next->value),
			input->outfile = -1, set_status(1, 1),
			(*token)->next->flag2 = -1, 0);
	input->outfile = open_file((*token)->next->value, 3);
	if (input->outfile == -1)
		return (err_no_file_dir("minishell", (*token)->next->value),
			set_status(1, 1), (*token)->next->flag2 = -1, 0);
	return (1);
}

static int	open_r_in(t_token **token, t_input *input)
{
	if ((*token)->next->flag == 4)
	{
		ft_close(input->outfile);
		ft_close(input->infile);
		input->outfile = -1;
		input->infile = -1;
	}
	if (input->infile == -1 || input->outfile == -1)
		return (0);
	if (input->infile >= 0)
		ft_close(input->infile);
	if (access((*token)->next->value, F_OK) == -1)
		return (input->infile = -1,
			err_no_file_dir("minishell", (*token)->next->value),
			set_status(1, 1), (*token)->next->flag2 = -1, 0);
	input->infile = open_file((*token)->next->value, 1);
	if (input->infile == -1)
		return (err_prmsn("minishell", (*token)->next->value),
			set_status(1, 1), (*token)->next->flag2 = -1, 0);
	return (1);
}

static int	open_r_out(t_token **token, t_input *input)
{
	if ((*token)->next->flag == 4)
	{
		ft_close(input->outfile);
		ft_close(input->infile);
		input->outfile = -1;
		input->infile = -1;
	}
	if (input->infile == -1 || input->outfile == -1)
		return (0);
	if (input->outfile >= 0)
		ft_close(input->outfile);
	if (access((*token)->next->value, F_OK) == 0
		&& access((*token)->next->value, W_OK) == -1)
		return (err_prmsn("minishell", (*token)->next->value),
			set_status(1, 1), input->outfile = -1,
			(*token)->next->flag2 = -1, 0);
	input->outfile = open_file((*token)->next->value, 2);
	if (input->outfile == -1)
		return (err_no_file_dir("minishell", (*token)->next->value),
			set_status(1, 1), (*token)->next->flag2 = -1, 0);
	return (1);
}

static int	open_heredock(t_token **token, t_input *input)
{
	if ((*token)->next->flag == 4)
	{
		input->outfile = -1;
		input->infile = -1;
	}
	if (input->infile == -1 || input->outfile == -1)
		return (0);
	if (input->infile >= 0)
		ft_close(input->infile);
	input->infile = (*token)->next->heredoc_fd;
	return (1);
}

void	open_files(t_token **token, t_input *input, t_token **data)
{
	if ((*token)->type == HEREDOC)
		open_heredock(token, input);
	else if ((*token)->type == APPEND)
		open_append(token, input);
	else if ((*token)->type == R_IN)
		open_r_in(token, input);
	else if ((*token)->type == R_OUT)
		open_r_out(token, input);
	if ((*data)->value == (*token)->value)
	{
		if ((*token)->next->next)
			*data = (*token)->next->next;
		(*token) = (*token)->next;
		(*token) = (*token)->next;
	}
	else
	{
		(*token) = (*token)->next;
		(*token) = (*token)->next;
	}
}
