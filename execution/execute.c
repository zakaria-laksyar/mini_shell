/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/27 16:02:44 by aessaadi          #+#    #+#             */
/*   Updated: 2025/07/05 16:58:41 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_is_builtin(char *cmd)
{
	if (!cmd)
		return (0);
	if (ft_strcmp(cmd, "echo") == 0)
		return (1);
	else if (ft_strcmp(cmd, "cd") == 0)
		return (1);
	else if (ft_strcmp(cmd, "pwd") == 0)
		return (1);
	else if (ft_strcmp(cmd, "export") == 0)
		return (1);
	else if (ft_strcmp(cmd, "unset") == 0)
		return (1);
	else if (ft_strcmp(cmd, "env") == 0)
		return (1);
	else if (ft_strcmp(cmd, "exit") == 0)
		return (1);
	return (0);
}

int	run_builtin(t_cmd *cmd, t_shell **shell, int print)
{
	if (ft_strcmp(cmd->cmd[0], "echo") == 0)
		return (ft_echo(cmd->cmd));
	else if (ft_strcmp(cmd->cmd[0], "cd") == 0)
		return (ft_cd(cmd->cmd, (*shell)->env));
	else if (ft_strcmp(cmd->cmd[0], "pwd") == 0)
		return (ft_pwd());
	else if (ft_strcmp(cmd->cmd[0], "export") == 0)
		return (ft_export(cmd->cmd, &(*shell)->env));
	else if (ft_strcmp(cmd->cmd[0], "unset") == 0)
		return (ft_unset(cmd->cmd, &(*shell)->env));
	else if (ft_strcmp(cmd->cmd[0], "env") == 0)
		return (ft_env((*shell)->env));
	else if (ft_strcmp(cmd->cmd[0], "exit") == 0)
		return (ft_exit(cmd->cmd, shell, print));
	return (0);
}

int	exec_child_builtin(t_cmd *cmd, t_shell **shell, int print)
{
	int	exit_status;

	(*shell)->last_pid = fork();
	if ((*shell)->last_pid == -1)
		return (ft_close(cmd->infile), ft_close(cmd->outfile), -1);
	if ((*shell)->last_pid == 0)
	{
		if (cmd->outfile == 0 && !cmd->next)
			(ft_close_fds((*shell)->cmds), exit(0));
		if (dup2(cmd->infile, STDIN_FILENO) == -1)
			(ft_close_fds((*shell)->cmds), exit(0));
		if (dup2(cmd->outfile, STDOUT_FILENO) == -1)
			(ft_close_fds((*shell)->cmds), exit(0));
		ft_close_fds((*shell)->cmds);
		exit_status = run_builtin(cmd, shell, print);
		free_shell(shell);
		exit(exit_status);
	}
	ft_close(cmd->infile);
	ft_close(cmd->outfile);
	return (0);
}

int	exec_cmd(t_cmd *cmd, char **envp, t_shell **shell)
{
	(*shell)->last_pid = fork();
	if ((*shell)->last_pid == -1)
		return (ft_close(cmd->infile), ft_close(cmd->outfile), -1);
	if ((*shell)->last_pid == 0)
	{
		signal(SIGQUIT, SIG_DFL);
		if (cmd->outfile == 0 && !cmd->next)
			(ft_close_fds((*shell)->cmds), exit(0));
		if (dup2(cmd->infile, STDIN_FILENO) == -1)
			(ft_close_fds((*shell)->cmds), exit(0));
		if (dup2(cmd->outfile, STDOUT_FILENO) == -1)
			(ft_close_fds((*shell)->cmds), exit(0));
		ft_close_fds((*shell)->cmds);
		if (!cmd->pathname)
			return (exit(0), -2);
		execve(cmd->pathname, cmd->cmd, envp);
		exec_with_bash(cmd->pathname, envp);
	}
	ft_close(cmd->infile);
	ft_close(cmd->outfile);
	return (1);
}

void	exec_with_bash(char *pathname, char **envp)
{
	char	**cmd;

	if (access("/bin/bash", X_OK | F_OK) != 0)
		return ;
	cmd = malloc(sizeof(char *) * 3);
	if (!cmd)
		exit(1);
	cmd[0] = "/bin/bash";
	cmd[1] = pathname;
	cmd[2] = NULL;
	execve("/bin/bash", cmd, envp);
	exit(1);
}
