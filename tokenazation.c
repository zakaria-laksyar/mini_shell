/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenazation.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 09:27:02 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/12 10:17:34 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"
int ft_is_whitespace(char c)
{
	return (c == 32 || c == '\t');
}
int ft_is_special_character(char c)
{
	return (c == '|' || c == '<' || c == '>');
}
char *extract_line(char *str, int *start, int *end)
{
	if (!str)
		return (NULL);
	char *line = ft_strndup(&str[*start] , *end - *start + 1);
	return (line);
}
char *find_other_qoute(char *str, int *start, int *index)
{
	char	*line;

	line = NULL;
	while(str[*index] && str[*index] != ' ' && str[*index] != '\t')
	{
		if (str[*index] == '"')
			if (!return_qoute(str, index, str[*index]))
				return (NULL);
		if(str[*index] == '\'')
			if (!return_qoute(str, index, str[*index]))
				return (NULL);
		if (!str[*index])
			break;
		(*index)++;
	}
	line = extract_line(str, start, index);
	(*index)++;
	return (line);
}

int	return_qoute(char *str, int *i, char c)
{
	int flag;
	
	flag = 1;
	(*i)++;
	while(str[*i])
	{
		if (str[*i] == c)
		{
			flag++;
			break ;	
		}
		(*i)++;
	}
	if (flag % 2)
		return (0);
	return (1);
}
void is_redirection(t_token **data, char c, int *index)
{
	(*index)++;
	if (c == '|')
		ft_lstadd_back(data, ft_lstnew("|", PIPE));
	else if (c == '>')
		ft_lstadd_back(data, ft_lstnew(">", R_OUT));
	else
		ft_lstadd_back(data, ft_lstnew("<", R_IN));
}
void is_apend_or_heredock(t_token **data, char c, int *index)
{
	(*index) += 2;
	if (c == '>')
		ft_lstadd_back(data, ft_lstnew(">>", APPEND));
	else
		ft_lstadd_back(data, ft_lstnew("<<", HEREDOC));
	
}
int handle_qoutes(t_token **data, char *str, int start, int *index)
{
	char *line = find_other_qoute(str, &start, index);
	if (!line)
		return (0);
	ft_lstadd_back(data, ft_lstnew(line , IN_QOUTE));
	free(line);
	return (1);
}

int	handle_word(t_token **data, char *str, int start, int *index)
{
	int flag = 0;
	while (str[*index]  && !ft_is_whitespace(str[*index]) && !ft_is_special_character(str[*index]))
	{
		if(str[*index] == '\'' || str[*index] == '"')
		{
			flag = 1;	
			if (!return_qoute(str, index, str[*index]))
				return (0);
		}
		(*index)++;
	}
	char *line = ft_strndup(&str[start] , *index - start);
	if (!line)
		return 0;
	if(flag)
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
		return (0);
	while (str[i])
	{
		while (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
			i++;
		if (!str[i])
			break;
		if (str[i] == '\'' || str[i] == '"')
		{
			if (!handle_qoutes(data, str, i, &i))
				return (0);
		}
		else if ((str[i] == '>' && str[i + 1] == '>') || (str[i] == '<' && str[i + 1] == '<'))
			is_apend_or_heredock(data, str[i], &i);
		else if (str[i] == '|' || str[i] == '>' || str[i] == '<')
			is_redirection(data, str[i], &i); 
		else
			if(!handle_word(data, str, i, &i))
				return (0);
		if (!str[i - 1])
			break;
	}
	return (1);
}
