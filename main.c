/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 14:49:50 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/03 13:02:52 by zalaksya         ###   ########.fr       */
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
		if (data->next && data->type == HEREDOK && data->next->type == R_IN)
			k++;
		if (data->next && data->type == APPEND && data->next->type == R_OUT)
			k++;
		if (data->next && data->type == HEREDOK && data->next->type == PIPE)
			k++;
		// if (data->next && data->type == R_IN && data->next->type == PIPE)
		// 	k++;
		if (data->next && data->type == R_OUT && data->next->type == PIPE)
			k++;
		if (data->next && data->type == APPEND && data->next->type == PIPE)
			k++;
		if (data->next && data->type == APPEND && data->next->type == APPEND)
			k++;
		if (data->next && data->type == HEREDOK && data->next->type == HEREDOK)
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
char *find_other_qoute(char *str, int *start, int *index, char c)
{
	(*index)++;
	while (str[*index] && str[*index] != c)
		(*index)++;
	if (str[*index] == c && !((str[*index + 1] == ' ' || str[*index + 1] == '\t')))
	{
		while (str[*index] && str[*index + 1] != ' ' && str[*index + 1] != '\t')
		(*index)++;
	}
	char *line = extract_line(str, start, index);
	(*index)++;
	return (line);
}
int space(char c)
{
	return (c == 32 || (c >= 9 && c <= 13));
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
void tokenazation(t_token **data, char *str)
{
	int	i;
	int	flag;
	
	i = 0;
	flag = 0;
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
			if (str[i] == '"')
				flag = 1;
			int start = i;
			char *line = find_other_qoute(str, &start, &i, str[i]);
			if (!line)
				exit(1);
			if(flag)
			{
				ft_lstadd_back(data, ft_lstnew(line , WORD));
				flag = 0;
			}
			else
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
			ft_lstadd_back(data, ft_lstnew("<<", HEREDOK));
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
			while (str[i]  && !ft_is_whitespace(str[i]) && !ft_is_special_character(str[i]))
			{
				if(str[i] == '\'' || str[i] == '"')  
					return_qoute(str, &i, str[i]);
				i++;
			}
				
			int end = i;
			char *line = ft_strndup(&str[start] , end - start);
			if (!line)
				break ;
			ft_lstadd_back(data, ft_lstnew(line, WORD));
			free(line);
			continue;
		}
	}
}

// void	create_execute_struct(t_token **data, t_cmd **cmd)
// {
// 	t_token *current = *data;
// 	char **args = NULL;
// 	int count = 0;
// 	int i = 0;
// 	t_cmd	*tmp;
// 	tmp = *cmd;
// 	while (current)
// 	{
// 		if(current->next && (current->type == R_OUT || current->type == HEREDOK))
// 		{
// 			(*cmd)->outfile = open(current->next->value, O_CREAT | O_TRUNC | O_WRONLY);
// 			printf("otufile  :%d\n", (*cmd)->outfile);
// 		}
// 		else if(current->next &&  (current->type == R_IN || current->type == APPEND))
// 		{
// 			puts("ay zbi");
// 			if (current->type == APPEND)
// 				 (*cmd)->infile = open(current->next->value, O_CREAT | O_WRONLY | O_APPEND, 0777);
// 			else
// 				 (*cmd)->infile= open(current->next->value, O_RDONLY, 0777);
// 		}
// 		else if (current->type == PIPE || !current)
// 		{
// 			args = malloc(sizeof(char *) * (count + 1));
// 			while (i < count)
// 			{
// 				args[i++] = ft_strdup(current->value);
// 				current = current->next;
// 			}
// 			args[i] = NULL;
// 			count = 0;
// 			if (current->type == PIPE)
// 				ft_add_back(cmd, ft_new(*cmd));
// 		}
// 		puts("hh");
// 		count++;
// 		current = current->next;
// 	}
// }


#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

void create_execute_struct(t_token **data, t_cmd **cmd) {
    t_token *current = *data;
    // t_cmd *tmp = *cmd;
    char **args = NULL;
    int count = 0;

    while (current) {
        if (current->type == R_OUT || current->type == HEREDOK || current->type == APPEND) {
            // Check if next token exists (filename)
            if (!current->next || !current->next->value) {
                fprintf(stderr, "Error: No file after >, >>, or <\n");
                return;
            }

            // Handle output redirection (> or >>)
            if (current->type == R_OUT || current->type == HEREDOK) {
                (*cmd)->outfile = open(current->next->value, O_CREAT | O_TRUNC | O_WRONLY, 0644);
                if ((*cmd)->outfile == -1) {
                    perror("open(outfile) failed");
                    return;
                }
                printf("outfile: %d\n", (*cmd)->outfile);
            }
            // Handle append (>>)
            else if (current->type == APPEND) {
                (*cmd)->outfile = open(current->next->value, O_CREAT | O_WRONLY | O_APPEND, 0644);
                if ((*cmd)->outfile == -1) {
                    perror("open(append) failed");
                    return;
                }
            }
            current = current->next;  // Skip filename token
        }
        else if (current->type == R_IN) {
            // Check if next token exists (filename)
            if (!current->next || !current->next->value) {
                fprintf(stderr, "Error: No file after <\n");
                return;
            }

            (*cmd)->infile = open(current->next->value, O_RDONLY);
            if ((*cmd)->infile == -1) {
                perror("open(infile) failed");
                return;
            }
            current = current->next;  // Skip filename token
        }
        else if (current->type == PIPE || !current->next) {
            // Allocate args array (+1 for NULL terminator)
            args = malloc(sizeof(char *) * (count + 1));
            if (!args) {
                perror("malloc failed");
                return;
            }

            // Copy arguments into args[]
            t_token *arg_start = current;
            for (int i = 0; i < count; i++) {
                if (!arg_start) break;  // Safety check
                args[i] = ft_strdup(arg_start->value);
                if (!args[i]) {
                    perror("ft_strdup failed");
                    while (i-- > 0) free(args[i]);
                    free(args);
                    return;
                }
                arg_start = arg_start->next;
            }
            args[count] = NULL;  // NULL-terminate args array
            (*cmd)->cmd = args;  // Assign to cmd struct

            // Reset for next command (if pipe)
            count = 0;
            if (current->type == PIPE) {
                ft_add_back(cmd, ft_new(*cmd));
                *cmd = (*cmd)->next;  // Move to next cmd node
            }
        }
        else {
            count++;  // Count non-redirect tokens as arguments
        }
        current = current->next;
    }
}
int	parsing(char *line, char **env)
{
	t_token *data;
	t_cmd *cmd;
	(void)env;
	data = NULL;
	tokenazation(&data, line);
	if (check_syntax(data))
		return (1);
	create_execute_struct(&data, &cmd);
	while(cmd)
	{
		// int i = 0;
		printf("value :[%s]\n", cmd->cmd[1]);
		cmd = cmd->next;
	}
	// 	while (cmd->cmd[i])
	// 	{
	// 		printf("\"%s\", ", cmd->cmd[i]);
	// 		i++;
	// 	}
	// 	printf("}\n");
	// 	cmd = cmd->next;
	// }
	// while (env[i])
	// {
	// 	char **ar = ft_split(env[i], '=');
	// 	if (!ar)
	// 		return (1);
	// 	else
	// 		ft_env_addback(&nv, ft_env_new(ar));
	// 	i++;
	// }
	return (0);	
}

int main (int ac, char **av, char **env)
{
	(void) ac;
	(void) av;
	char *line = NULL;
	while (1)
	{
		line = readline("shell@7331:~ ");
		if (!line)
			break ;
		add_history(line);
		if (parsing(line, env))
			perror("syntax error");
		free(line);
	}
	return (0);
}

		// /*if (current->type == R_OUT)
		// 	tmp->outfile = open(current->next->value, O_CREAT | O_TRUNC | O_WRONLY);
		// else if (current->type == R_IN || current->type == APPEND)
		// {
		// 	current = current->next;
		// 	if (current->type == APPEND)
		// 		tmp->outfile = open(current->value, O_CREAT | O_WRONLY | O_APPEND, 0777);
		// 	else
		// 		tmp->infile = open(current->value, O_RDONLY, 0777);
