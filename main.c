/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 14:49:50 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/12 10:11:13 by zalaksya         ###   ########.fr       */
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
		if (data->next && data->type == R_IN && data->next->type == PIPE)
			k++;
		if (data->next && data->type == R_OUT && data->next->type == R_OUT)
			k++;
		if (!data->next && data->type == R_OUT)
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

void check_list(t_token *data)
{
	while (data)
	{
		if(!data->value)
		{
			if (data->next)
				data->prev->next = data->next;
			if (data->prev)
				data->next->prev = data->prev;
			free(data->value);
			data->next = NULL;
			data->prev = NULL;
		}
		data = data->next;
	}
		
}

int	parsing(char *line, char **enve)
{
	(void)enve;
	t_token *data;
	t_cmd *cmd;
	t_env *env;

	env = NULL;
	data = NULL;
	cmd = NULL;
	if (!tokenazation(&data, line))
		return (1);
	if (check_syntax(data))
		return (1);
	parse_envirement(&env, enve);
	expanding(data, env);  
	remove_qoutes(data);
	check_list(data);
	// create_execute_struct(&data, &cmd, env);
	while(data)
	{
		// int i = 0;
			printf("value :[%u]   node :{%s}\n", data->type, data->value);
		// puts("\n\n\n");
		data = data->next;
	}
	return (0);	
}


void    handle_ctrl_d()
{
	exit(0);
}
void    handle_ctrl_c()
{
    write(2, "shell@7331\n", 12);
    rl_replace_line("", 0);
    rl_on_new_line();
    rl_redisplay();
}


int main (int ac, char **av, char **env)
{
	(void) ac;
	(void) av;
	char *line = NULL;
	while (1)
	{

		signal(SIGINT, handle_ctrl_c);  // c
		signal(SIGKILL, handle_ctrl_d);  // d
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