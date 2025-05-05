/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 14:49:50 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/05 19:06:56 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"

void	ft_putstr_fd(char *s, int fd)
{
	size_t	i;

	if (!s || fd < 0)
		return ;
	i = 0;
	while (s[i])
	{
		write(fd, &s[i], 1);
		i++;
	}
}

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	while (n--)
	{
		if ((unsigned char)*s1 != (unsigned char)*s2 \
			|| *s1 == '\0' || *s2 == '\0')
			return ((unsigned char)*s1 - (unsigned char)*s2);
		s1++;
		s2++;
	}
	return (0);
}
int	create_tmp_file(void)
{
	int		i;
	int		fd;
	char	*path;

	i = 0;
	while (i < 10000)
	{
		path = ft_strjoin("/tmp/heredoc_", ft_itoa(i));
		if (!path)
			return (-1);
		fd = open(path, O_CREAT | O_EXCL | O_WRONLY, 0600);
		if (fd != -1)
		{
			if (unlink(path) == -1)
				return (close(fd), -1);
			return (fd);
		}
		i++;
	}
	return (-1);
}

int	check_limiter(char *line, char *limiter)
{
	int	hdl_len;

	hdl_len = ft_strlen(limiter);
	if (ft_strncmp(line, limiter, hdl_len) == 0 && line[hdl_len] == '\n')
		return (1);
	return (0);
}

int	ft_heredoc(char *limiter)
{
	int	fd;
	char	*line;

	fd = create_tmp_file();
	printf("fd :%d\n", fd);
		while (1)
	{
		ft_putstr_fd("> ", 1);
		line = get_next_line(0);
		if (!line || check_limiter(line, limiter) == 1)
			break ;
		ft_putstr_fd(line, fd);
	}
	return (fd);
}
int check_syntax(t_token *data)
{
	int k = 0;
	while (data)
	{
		if (data->next && data->type == PIPE && data->next->type == PIPE)
			k++;
		if (data->type == PIPE && (!data->next || !data->prev))
			k++;
		if (data->next && data->type == HEREDOC && data->next->type == R_IN)
			k++;
		if (data->next && data->type == APPEND && data->next->type == R_OUT)
			k++;
		if (data->next && data->type == HEREDOC && data->next->type == PIPE)
			k++;
		if (data->next && data->type == R_OUT && data->next->type == PIPE)
			k++;
		if (data->next && data->type == APPEND && data->next->type == PIPE)
			k++;
		if (data->next && data->type == APPEND && data->next->type == APPEND)
			k++;
		if (data->next && data->type == HEREDOC && data->next->type == HEREDOC)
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
void extaract_command(t_cmd **cmd, t_token **data,t_input *input, int *count)
{
	int i;

	i = 0;
	input->cmd = malloc(sizeof(char *) * (*count + 1));
	while(i < *count)
	{
		input->cmd[i++] = ft_strdup((*data)->value);
		(*data) = (*data)->next;
		
	}
	input->cmd[i] = NULL;
	ft_add_back(cmd ,ft_new(input));
	*count = 0;
	
}

void open_files(t_token **token, t_input *input)
{
	if ((*token)->type == APPEND)
	{
		if(input->outfile >= 0)
			close(input->outfile);
		input->outfile = open((*token)->next->value, O_CREAT | O_WRONLY | O_APPEND, 0777);
	}
	else if ((*token)->type == R_OUT)
	{
		if(input->outfile >= 0)
			close(input->outfile);
		input->outfile= open((*token)->next->value, O_WRONLY, 0777);
	}
	else if ((*token)->type == R_IN)
	{
		if(input->infile >= 0)
			close(input->outfile);
		input->infile = open((*token)->next->value, O_CREAT | O_TRUNC | O_WRONLY);
	}
	else
	{
		if(input->infile >= 0)
			close(input->infile);
		input->infile = ft_heredoc((*token)->next->value);
	}
	(*token) = (*token)->next;
	(*token) = (*token)->next;
	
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
	ft_lstadd_back(data, ft_lstnew(line , WORD));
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

void	create_execute_struct(t_token **data, t_cmd **cmd)
{
	int count;
	t_token *current;
	t_input *input;

	current = *data;
	count = 0;
	input = malloc(sizeof(t_input));
	while (current)
	{
		input->infile = -2;
		input->outfile = -2;
		if(current && current->next && current->type != WORD && current->type != PIPE)
			open_files(&current, input);
		if (!current || current->type == PIPE)
		{
			extaract_command(cmd, data, input, &count);
			if (!current)
				break;
			if (current->type == PIPE)
			{
				current = current->next;
				*data = current;
			}
		}
		count++;
		current = current->next;
	}
}

int	parsing(char *line, char **env)
{
	t_token *data;
	t_cmd *cmd = NULL;
	(void)env;
	data = NULL;
	tokenazation(&data, line);
	if (check_syntax(data))
		return (1);
	create_execute_struct(&data, &cmd);
	while(cmd)
	{
		int i = 0;
		while(cmd->cmd[i])
			printf("value :[%s]\n", cmd->cmd[i++]);
		// puts("\n\n\n");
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
