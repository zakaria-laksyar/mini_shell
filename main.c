/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 14:49:50 by zalaksya          #+#    #+#             */
/*   Updated: 2025/04/22 21:28:28 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"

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
	return (c == 32 || (c >= 9 && c <= 13));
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
        exit(1);
    }
    char *line = extract_line(str, start, index);
    (*index)++;
    return (line);
}
void tokenazation(t_token **data, char *str)
{
	int	i;
	
	i = 0;
	if (!str)
		return ;
	*data = NULL;
	while (str[i])
	{
		while (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
			i++;
		if (!str[i])
			break;
		if (str[i] == '\'' || str[i] == '"')
		{
			int start = i;
			char *line = find_other_qoute(str, &start, &i, str[i]);
			if (!line)
				break ;
			ft_lstadd_back(data, ft_lstnew(line , QOUTE_WORD));
			free(line);
			continue;
		}
		if (str[i] == '|')
		{	
			ft_lstadd_back(data, ft_lstnew("|", PIPE));
			i++;	
		}
		else if (str[i] == '>' && str[i + 1] == '>')
		{	
			ft_lstadd_back(data, ft_lstnew(">>", AEPPEND));
			i += 2;
		}
		else if (str[i] == '<' && str[i + 1] == '<')
		{	
			ft_lstadd_back(data, ft_lstnew("<<", HERDOK));
			i += 2;	
		}
		else if (str[i] == '>')
		{	
			ft_lstadd_back(data, ft_lstnew(">", R_OUT));
			i++;    
		}
		else if (str[i] == '<')
		{
			
			ft_lstadd_back(data, ft_lstnew("<", R_IN));
			i++;
		}
		else
		{
			int start = i;
			while (str[i] && !ft_is_special_character(str[i]) && !ft_is_whitespace(str[i]))
			i++;
			int end = i;
			char *line = extract_line(str, &start, &end);
			if (!line)
				break ;
			ft_lstadd_back(data, ft_lstnew(line, WORD));
			free(line);
		}
	}
}	


void parsing(char *line)
{
	t_token *data;
	
	data = NULL;
	tokenazation(&data, line);
	while(data)
	{
		printf("value :%s, type :%u\n", data->value, data->type);
		data = data->next;
	}	
}

int main (void)
{
	char *line = NULL;
	while ((line = readline("shell> ")))
	{
		add_history(line);
		parsing(line);
		free(line);
	}
	return (0);
}
