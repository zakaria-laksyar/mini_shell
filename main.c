/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 14:49:50 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/01 18:27:50 by zalaksya         ###   ########.fr       */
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
		printf("syntax error: unclosed quoteminishell `%c'\n", c);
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
				ft_lstadd_back(data, ft_lstnew(line , IN_D_QOUTE));
				flag = 0;
			}
			else
			{
				ft_lstadd_back(data, ft_lstnew(line , IN_S_QOUTE));
			}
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
void	create_execute_struct(t_token *data, t_cmd **cmd)
{
    t_token *current = data;
    char **args = NULL;
    int count = 0;
    int i;
    while (current)
    {
		if (current->type == PIPE || !current->next)
		{
			if (!current->next && current->type != PIPE)
				count++;
			args = malloc(sizeof(char *) * (count + 1));
			if (!args)
				return;
			current = data;
			i = 0;
			while (i < count)
			{
				args[i++] = ft_strdup(current->value);
				current = current->next;
			}
			args[count] = NULL;
			ft_add_back(cmd, ft_new(args));
			if (current && current->type == PIPE)
			{
				current = current->next;
				data = current;
				count = 0;
				continue;
			}
			else
				break;
		}
		count++;
		current = current->next;
    }
}
void open_files(t_cmd *cmd)
{
	while(cmd)
	{
		int i = 0;
		while(cmd->cmd[i])
		{
			if (!ft_strcmp(cmd->cmd[i], "<"))		
				cmd->infile = open(cmd->cmd[i + 1], O_RDONLY, 0777);
			else if (!ft_strcmp(cmd->cmd[i], ">>"))
				cmd->outfile = open(cmd->cmd[i + 1], O_CREAT | O_WRONLY | O_APPEND, 0777);
			else if (!ft_strcmp(cmd->cmd[i], ">"))
				cmd->outfile = open(cmd->cmd[i + 1], O_CREAT | O_TRUNC | O_WRONLY, 0777);
			if (cmd->infile == -1 || cmd->outfile == -1)
				break;
			i++;
		}
		cmd = cmd->next;
	}
}
// void exanding(t_token *data)
// {
// 	while(data)
// 	{
// 		if(data->type == WORD)
//			dolar(data->value);
//		if(data->type == IN_D_QOUTE)
// 			expand
// 	}
	
// }
int	parsing(char *line, char **env)
{
	t_token *data;
	t_cmd *cmd;
	// t_env *nv;
	// int	i = 0;
	(void)env;
	data = NULL;
	cmd = NULL;
	tokenazation(&data, line);
	if (check_syntax(data))
		return (1);
	// expanding(data);
	create_execute_struct(data, &cmd);
	// open_files(cmd);
	while(data)
	{
		// int i = 0;
		printf("value :%s, type :%u\n", data->value, data->type);
		data = data->next;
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

