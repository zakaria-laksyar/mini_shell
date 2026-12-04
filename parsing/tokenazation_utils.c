/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenazation_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 13:23:58 by zalaksya          #+#    #+#             */
/*   Updated: 2025/06/19 12:00:34 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	is_apend_or_heredock(t_token **data, char c, int *index)
{
	(*index) += 2;
	if (c == '>')
		ft_lstadd_back(data, ft_lstnew(">>", APPEND));
	else
		ft_lstadd_back(data, ft_lstnew("<<", HEREDOC));
}

int	handle_qoutes(t_token **data, char *str, int start, int *index)
{
	char	*line;

	line = find_other_qoute(str, &start, index);
	if (!line)
		return (0);
	ft_lstadd_back(data, ft_lstnew(line, IN_QOUTE));
	free(line);
	return (1);
}

int	calculate_lenght(char *str, int *index, int *flag)
{
	while (str[*index] && !ft_is_whitespace(str[*index])
		&& !ft_is_special_character(str[*index]))
	{
		if (str[*index] == '\'' || str[*index] == '"')
		{
			*flag = 1;
			if (!return_qoute(str, index, str[*index]))
				return (0);
		}
		(*index)++;
	}
	return (1);
}

static void	is_redirection(t_token **data, char c, int *index)
{
	(*index)++;
	if (c == '|')
		ft_lstadd_back(data, ft_lstnew("|", PIPE));
	else if (c == '>')
		ft_lstadd_back(data, ft_lstnew(">", R_OUT));
	else
		ft_lstadd_back(data, ft_lstnew("<", R_IN));
}

void	handle_redirection(t_token **data, char *str, int *i)
{
	if ((str[*i] == '>' && str[*i + 1] == '>')
		|| (str[*i] == '<' && str[*i + 1] == '<'))
		is_apend_or_heredock(data, str[*i], i);
	else if (str[*i] == '|' || str[*i] == '>' || str[*i] == '<')
		is_redirection(data, str[*i], i);
}
