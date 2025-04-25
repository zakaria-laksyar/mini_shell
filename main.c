/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 14:49:50 by zalaksya          #+#    #+#             */
/*   Updated: 2025/04/25 20:20:25 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"

int check_syntax(t_token *data)
{
	int k = 0;
	while (data && data->next)
	{
		if (data->type == PIPE && data->next->type == PIPE)
			k++;
		if (data->type == HERDOK && data->next->type == R_IN)
			k++;
		if (data->type == APPEND && data->next->type == R_OUT)
			k++;
		if (data->type == HERDOK && data->next->type == PIPE)
			k++;
		if (data->type == R_IN && data->next->type == PIPE)
			k++;
		if (data->type == R_OUT && data->next->type == PIPE)
			k++;
		if (data->type == APPEND && data->next->type == PIPE)
			k++;
		if (data->type == APPEND && data->next->type == APPEND)
			k++;
		if (data->type == HERDOK && data->next->type == HERDOK)
			k++;
		if (data->type == R_IN && data->next->type == R_IN)
			k++;
		if (data->type == R_OUT && data->next->type == R_OUT)
			k++;
		if (data->type == R_IN && data->next->type == R_OUT)
			k++;
		if (data->type == R_OUT && data->next->type == R_IN)
			k++;
		data = data->next;
	}
	if (k != 0)
		return(1);
	return (0);
}
int	ft_strcmp(char *s1, char *s2)
{
		int	i;
		i = 0;
		while (s1[i] && s2[i] && s1[i] == s2[i])
			i++;
		return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}
int ft_is_whitespace(char c)
{
	return (c == 32 || c == '\'' || c == '"' || (c >= 9 && c <= 13));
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
char *find_other_qoute(char *str, int *start, int *index, char c)
{
	(*index)++;
	while (str[*index] && str[*index] != c)
		(*index)++;
	if (str[*index] != c)
	{
		printf("syntax error: unclosed quote `%c'\n", c);
		return (NULL);
	}
	char *line = extract_line(str, start, index);
	(*index)++;
	return (line);
}
int space(char c)
{
	return (c == 32 || (c >= 9 && c <= 13));
}
void tokenazation(t_token **data, char *str)
{
	int	i;
	
	i = 0;
	int beging;
	int index = 0;
	int flag = 0;
	if (!str)
		return ;
	*data = NULL;
	while (str[i])
	{
		while  (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
			i++;
		if (!str[i])
			break;
		if (str[i] == '$')
		{
			beging = i;
			while(str[i] && str[i] == '$')
				i++;
			flag = 1;
		}
		if (flag)
		{
			char *tz = ft_strndup(&str[beging], i - beging);
			ft_lstadd_back(data, ft_lstnew(tz , EXPAND));
			free(tz);
			flag = 0;
			continue;
		}	
		if (str[i] == '\'' || str[i] == '"')
		{
			if (index == '"')
				index = 1;
			int start = i;
			char *line = find_other_qoute(str, &start, &i, str[i]);
			if (!line)
				exit(1);
			if (index)
				ft_lstadd_back(data, ft_lstnew(line , IN_D_QOUTE));
			else
				ft_lstadd_back(data, ft_lstnew(line , IN_S_QOUTE));
			free(line);
			continue;
		}
		if (str[i] == '|')
		{
			ft_lstadd_back(data, ft_lstnew("|", PIPE));
			i++;
			continue;
		}
		else if (str[i] == '>' && str[i + 1] == '>')
		{
			ft_lstadd_back(data, ft_lstnew(">>", APPEND));
			i += 2;
			continue;
		}
		else if (str[i] == '<' && str[i + 1] == '<')
		{
			ft_lstadd_back(data, ft_lstnew("<<", HERDOK));
			i += 2;
			continue;
		}
		else if (str[i] == '>')
		{
			ft_lstadd_back(data, ft_lstnew(">", R_OUT));
			i++;
			continue;   
		}
		else if (str[i] == '<')
		{	
			ft_lstadd_back(data, ft_lstnew("<", R_IN));
			i++;
			continue;
		}
		else
		{
			int start = i;
			while (str[i]  && !ft_is_whitespace(str[i]) && !ft_is_special_character(str[i]) )
				i++;
			int end = i;
			if (str[end] == '\'' || str[end] == '"')
				end = end - 1;
			char *line = ft_strndup(&str[start] , end - start);
			if (!line)
				break ;
			ft_lstadd_back(data, ft_lstnew(line, WORD));
			free(line);
			continue;
		}
	}
}
void ft_clear_node(t_token *data)
{
	printf("data :%s\n", data->value);
}
void expanding(t_token *data)
{
	puts("ay zki");
	while (data && data->next)
	{
		if (data->type == EXPAND && (data->next->type == IN_S_QOUTE || data->next->type == IN_D_QOUTE))
			ft_clear_node(&(*data));
		data = data->next;
		
	}
	
}

int	parsing(char *line)
{
	t_token *data;
	
	data = NULL;
	tokenazation(&data, line);
	if (check_syntax(data))
		return (1);
	expanding(data);
	// while(data)
	// {
	// 	printf("value :%s, type :%u\n", data->value, data->type);
	// 	data = data->next;
	// }
	return (0);	
}

int main (void)
{
	char *line = NULL;
	while (1)
	{
		line = readline("shell> ");
		if (!line)
			break ;
		add_history(line);
		if (parsing(line))
			perror("syntax error");
		free(line);
	}
	return (0);
}
