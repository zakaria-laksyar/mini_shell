/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 14:49:50 by zalaksya          #+#    #+#             */
/*   Updated: 2025/04/21 16:34:12 by zalaksya         ###   ########.fr       */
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

char *extract_line(char *str, int start, int end)
{
	int	i;

	i = 0;
	if (!str)
		return (NULL);
	while(i < start)
		i++;
	char *line = ft_strndup(&str[i] , end - start);
	return (line);
}
// void create_tokens(t_token **data, char *str)
// {
// 	if (!ft_strcmp(str, "|"))
//         ft_lstadd_back(data, ft_lstnew("|", PIPE));
//     else if (!ft_strcmp(str, "<<"))
//         ft_lstadd_back(data, ft_lstnew("<<", HERDOK));
//     else if (!ft_strcmp(str, ">>"))
//         ft_lstadd_back(data, ft_lstnew(">>", AEPPEND));
// 	else if (!ft_strcmp(str, ">"))
//         ft_lstadd_back(data, ft_lstnew(">", R_IN));
// 	else if (!ft_strcmp(str, "<"))
//         ft_lstadd_back(data, ft_lstnew("<", R_OUT));
// 	else
// 		ft_lstadd_back(data, ft_lstnew("kjebfiw", WORD));
// }
int ft_is_whitesapce(char c)
{
	return (c == 32 || (c >= 9 && c <= 13));
}
int ft_is_special_character(char c)
{
	return (c == '|' || c == '<' || c == '>');
}
char *find_other_qoute(char *str, int start, char c)
{
	int	i;
	int end;

	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			break;
		i++;
	}
	end = i;
	char *line = extract_line(str , start, end);
	return (line);
	
}

void tokenazation(t_token **data, char *str)
{
	int	i;
	
	i = 0;
	*data = NULL;
	while (str[i])
	{
		while(str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
			i++;
		if (!str[i])
			break ;
		if (str[i] == '\'' || str[i] == '"')
		{
			char *line = find_other_qoute(str, i, str[i]);
			ft_lstadd_back(data, ft_lstnew(line, WORD));
		}
		if (str[i] == '|')
			ft_lstadd_back(data, ft_lstnew("|", PIPE));
		else if (str[i] == '>' && str[i + 1] == '>')
    	    ft_lstadd_back(data, ft_lstnew(">>", AEPPEND));
		else if (str[i] == '<' && str[i + 1] == '<')
			ft_lstadd_back(data, ft_lstnew("<<", HERDOK));
		else if (str[i] == '>')
	        ft_lstadd_back(data, ft_lstnew(">", R_IN));
		else if (str[i] == '<')
        	ft_lstadd_back(data, ft_lstnew("<", R_OUT));
		else
		{
			int start = i;
			while(ft_is_whitesapce(str[i]) && ft_is_special_character(str[i]))
				i++;
			int end = i;
			char *line = extract_line(&str[i], start, end);
			ft_lstadd_back(data, ft_lstnew(line, WORD));
		}
		i++;
	}	
}

void parsing(char *line)
{
	t_token *data;

	data = NULL;
	   tokenazation(&data, line);
	while(data)
	{
			// if (data->type == PIPE)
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
