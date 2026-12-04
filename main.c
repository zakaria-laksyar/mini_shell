/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 17:11:04 by aessaadi          #+#    #+#             */
/*   Updated: 2025/07/04 08:29:05 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_sig = 0;

int	set_status(int exit_status, int flag)
{
	static int	status;

	if (flag == 1)
		status = exit_status;
	if (flag == 0)
		return (status);
	return (-1);
}

int	read_line_and_parsing(t_shell	**shell)
{
	char	*line;

	line = NULL;
	line = readline("miniSHELL:$ ");
	if (!line)
	{
		(free_shell(shell), write(1, "exit\n", 6));
		exit(set_status(0, 0));
	}
	if (g_sig == 2)
		return (g_sig = 0, free(line), set_status(130, 1), 1);
	if (line && *line != '\0')
		add_history(line);
	parsing(line, shell);
	if (g_sig == 2)
		return (g_sig = 0, 1);
	return (0);
}

int	main(int ac, char **av, char **envp)
{
	t_shell	*shell;

	if (!isatty(STDIN_FILENO) || !isatty(STDOUT_FILENO))
		exit(0);
	((void)av, (void)ac, init_t_shell(&shell, envp));
	while (1)
	{
		ft_signal();
		if (read_line_and_parsing(&shell) == 1)
			continue ;
		run_cmds(&shell);
		free_cmds(&shell->cmds);
	}
	free_shell(&shell);
	return (set_status(0, 0));
}
