/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenazation.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 09:27:02 by zalaksya          #+#    #+#             */
/*   Updated: 2025/06/19 18:18:39 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*extract_line(char *str, int *start, int *end)
{
	char	*line;

	line = NULL;
	if (!str)
		return (NULL);
	line = ft_strndup(&str[*start], *end - *start + 1);
	return (line);
}

char	*find_other_qoute(char *str, int *start, int *index)
{
	char	*line;

	line = NULL;
	while (str[*index])
	{
		if (str[*index] == '"' || str[*index] == '\'')
		{
			if (!return_qoute(str, index, str[*index]))
				return (NULL);
		}
		if (str[*index + 1] == ' ' || str[*index + 1] == '\t'
			|| str[*index + 1] == '|' || str[*index + 1] == '>'
			|| str[*index + 1] == '<')
			break ;
		(*index)++;
	}
	line = extract_line(str, start, index);
	(*index)++;
	return (line);
}

int	return_qoute(char *str, int *i, char c)
{
	int	flag;

	flag = 1;
	(*i)++;
	while (str[*i])
	{
		if (str[*i] == c)
		{
			flag++;
			break ;
		}
		(*i)++;
	}
	if (flag % 2 != 0)
		return (0);
	return (1);
}

int	handle_word(t_token **data, char *str, int start, int *index)
{
	char	*line;
	int		flag;

	flag = 0;
	line = NULL;
	if (!calculate_lenght(str, index, &flag))
		return (0);
	line = ft_strndup(&str[start], *index - start);
	if (!line)
		return (0);
	if (flag)
	{
		ft_lstadd_back(data, ft_lstnew(line, IN_QOUTE));
		flag = 0;
	}
	else
		ft_lstadd_back(data, ft_lstnew(line, WORD));
	free(line);
	return (1);
}

int	tokenazation(t_token **data, char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (1);
	while (str[i])
	{
		while (str[i] && ft_is_whitespace(str[i]))
			i++;
		if (!str[i])
			break ;
		if (str[i] == '\'' || str[i] == '"')
		{
			if (!handle_qoutes(data, str, i, &i))
				return (0);
		}
		else if (str[i] == '|' || str[i] == '>' || str[i] == '<')
			handle_redirection(data, str, &i);
		else
			if (!handle_word(data, str, i, &i))
				return (0);
		if (!str[i - 1])
			break ;
	}
	return (1);
}
