/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 14:49:50 by zalaksya          #+#    #+#             */
/*   Updated: 2025/04/30 09:37:16 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"

int check_syntax(t_token *data)
{
	int k = 0;
	while (data)
	{
		if (data->next && data->type == PIPE && data->next->type == PIPE)
			k++;
		if (data->type == PIPE && (!data->next || !data->prev))
			k++;
		if (data->next && data->type == HERDOK && data->next->type == R_IN)
			k++;
		if (data->next && data->type == APPEND && data->next->type == R_OUT)
			k++;
		if (data->next && data->type == HERDOK && data->next->type == PIPE)
			k++;
		if (data->next && data->type == R_IN && data->next->type == PIPE)
			k++;
		if (data->next && data->type == R_OUT && data->next->type == PIPE)
			k++;
		if (data->next && data->type == APPEND && data->next->type == PIPE)
			k++;
		if (data->next && data->type == APPEND && data->next->type == APPEND)
			k++;
		if (data->next && data->type == HERDOK && data->next->type == HERDOK)
			k++;
		if (data->next && data->type == R_IN && data->next->type == R_IN)
			k++;
		if (data->next && data->type == R_OUT && data->next->type == R_OUT)
			k++;
		if (data->next && data->type == R_IN && data->next->type == R_OUT)
			k++;
		if (data->next && data->type == R_OUT && data->next->type == R_IN)
			k++;
		data = data->next;
	}
	if (k)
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
	if (!str)
		return ;
	*data = NULL;
	while (str[i])
	{
		while  (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
			i++;
		if (!str[i])
			break;	
		if (str[i] == '\'' || str[i] == '"')
		{
			int start = i;
			char *line = find_other_qoute(str, &start, &i, str[i]);
			if (!line)
				exit(1);
			ft_lstadd_back(data, ft_lstnew(line , WORD));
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
			// if (str[end] == '\'' || str[end] == '"')
			// 	end = end - 1;
			char *line = ft_strndup(&str[start] , end - start);
			if (!line)
				break ;
			ft_lstadd_back(data, ft_lstnew(line, WORD));
			free(line);
			continue;
		}
	}
}
// void ft_clear_node(t_token *data)
// {
// 	printf("data :%s\n", data->value);
// }
// int ft_check(char *str)
// {
// 	printf("str :%s\n", str);
// 	int i;
	
// 	i = 0;
// 	while (str[i] && str[i] == '$')
// 		i++;
// 	if(ft_strlen(str) == i)
// 		return (-1);
// 	return (i);
	
// }
// void expanding(t_token *data)
// {
// 	while (data)
// 	{
// 		if (data->type == EXPAND)
// 		{
// 			if (ft_check(data->value))
// 				data->value = ft_strdup(&data->value[ft_check(data->value)]);
// 			else
// 			{
// 				data->prev->next = data-s\n", data->value);
// }
// }

char **duplicate_2d_array(char **src)
{
    int     i;
    char    **copy;

    if (!src)
        return NULL;

    i = 0;
    while (src[i])
        i++;

    copy = malloc(sizeof(char *) * (i + 1));
    if (!copy)
        return NULL;

    i = 0;
    while (src[i])
    {
        copy[i] = ft_strdup(src[i]);
        i++;
    }
    copy[i] = NULL;
    return copy;
}

// void	create_execute_struct(t_token **data, t_cmd **cmd)
// {
// 	int  i;

// 	i = 0;
// 	char **line = malloc(sizeof(char *) * ft_lstsize(*data));
// 	if (!line)
// 		return ;
// 	while(data)
// 	{
// 		if ( ((*data)->type != PIPE))
// 		{
// 			line[i] = ft_strdup((*data)->value);
// 			i++;
			
// 		}
// 		if ((*data)->type == PIPE)
// 		{
// 			line[i] = NULL;
// 			ft_add_back(cmd, ft_new(line));
// 		}
// 		*data = (*data)->next;
// 	}
// 	// line[i] = NULL;
// 	// exit(1);
// 	// t_cmd *new_cmd = ft_new(line);  // assume ft_new duplicates or stores line
// 	// 	ft_add_back(cmd, new_cmd);

// 	// 	if (*data && (*data)->type == PIPE)
// 	// 		*data = (*data)->next;
		
// }


void create_execute_struct(t_token *data, t_cmd **cmd)
{
    t_token *current = data;
    char **args = NULL;
    int arg_count = 0;
    int i;
    while (current)
    {
        if (current->type == PIPE || !current->next)
        {
            args = malloc(sizeof(char *) * (arg_count + 1));
            if (!args)
                return;
            current = data;
            i = 0;
            while (i < arg_count)
            {
                if (current->type != PIPE)
                {
                    args[i] = ft_strdup(current->value);
                    i++;
                }
                current = current->next;
            }
            args[arg_count] = NULL;
            
            // Add to command list
            ft_add_back(cmd, ft_new(args));
            if (current && current->type == PIPE)
            {
                current = current->next;
                data = current; 
                arg_count = 0;
                continue;
            }
            else
                break;
        }
        arg_count++;
        current = current->next;
    }
}


int	parsing(char *line)
{
	t_token *data;
	t_cmd *cmd;
	
	data = NULL;
	cmd = NULL;
	tokenazation(&data, line);
	if (check_syntax(data))
		return (1);
	// ft_indexig(data);
	// expanding(data);
	create_execute_struct(data, &cmd);
	while(cmd)
	{
		// if(cmd)
		// {
		// 	int i = 0;
		// 	while(cmd->cmd[i])
		// 	{
				printf("value :%s\n", cmd->cmd[0]);
		// 		i++;
		// 	}
		// }
		cmd = cmd->next;
	}
	return (0);	
}

int main (void)
{
	char *line = NULL;
	while (1)
	{
		line = readline("shell@1337:~ ");
		if (!line)
			break ;
		add_history(line);
		if (parsing(line))
			perror("syntax error");
		free(line);
	}
	return (0);
}
