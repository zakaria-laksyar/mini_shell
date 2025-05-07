/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenazation.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 09:27:02 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/07 09:26:08 by zalaksya         ###   ########.fr       */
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
	char c;
	c = str[*index];
	(*index)++;
	while (str[*index] && str[*index] != c)
		(*index)++;
	if (str[*index] != c)
	{
		perror("syntax error");	
		exit(1);
	}
	if (str[*index] == c && !((str[*index + 1] == ' ' || str[*index + 1] == '\t')))
	{
		while (str[*index] && str[*index + 1] != ' ' && str[*index + 1] != '\t')
		(*index)++;
	}
	char *line = extract_line(str, start, index);
	(*index)++;
	return (line);
}
void return_qoute(char *str, int *i, char c)
{
	(*i)++;
	while(str[*i])
	{
		if (str[*i] == c)
			break;
		(*i)++;
	}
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
void handle_qoutes(t_token **data, char *str, int start, int *index)
{
	char *line = find_other_qoute(str, &start, index);
	if (!line)
		return ;
	ft_lstadd_back(data, ft_lstnew(line , IS_IN_QOUTE));
	free(line);
}

void handle_word(t_token **data, char *str, int start, int *index)
{
	while (str[*index]  && !ft_is_whitespace(str[*index]) && !ft_is_special_character(str[*index]))
	{
		if(str[*index] == '\'' || str[*index] == '"')  
			return_qoute(str, index, str[*index]);
		(*index)++;
	}
	char *line = ft_strndup(&str[start] , *index - start);
	if (!line)
		return ;
	ft_lstadd_back(data, ft_lstnew(line, WORD));
	free(line);
}

void tokenazation(t_token **data, char *str)
{
	int	i;
	
	i = 0;
	if (!str)
		return ;
	while (str[i])
	{
		while  (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
			i++;
		if (!str[i])
			break;
		if (str[i] == '\'' || str[i] == '"')
			handle_qoutes(data, str, i, &i);
		else if ((str[i] == '>' && str[i + 1] == '>') || (str[i] == '<' && str[i + 1] == '<'))
			is_apend_or_heredock(data, str[i], &i);
		else if (str[i] == '|' || str[i] == '>' || str[i] == '<')
			is_redirection(data, str[i], &i); 
		else
			handle_word(data, str, i, &i);
	}
}