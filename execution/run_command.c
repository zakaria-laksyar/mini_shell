/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_command.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 17:01:31 by aessaadi          #+#    #+#             */
/*   Updated: 2025/07/05 18:39:47 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_cleanup(t_shell **shell, char **paths, char **envp)
{
	int	status;
	int	pid;

	free_ar(paths);
	free_ar(envp);
	pid = wait(&status);
	while (pid > 0)
	{
		if (pid == (*shell)->last_pid && (*shell)->last_pid != -1
			&& set_status(0, 0) == 0)
		{
			if (WIFEXITED(status))
				set_status(WEXITSTATUS(status), 1);
			if (WIFSIGNALED(status))
			{
				if (!handle_signals(status))
					return ;
			}
			else if (WIFSIGNALED(status) && WTERMSIG(status) != SIGPIPE)
				set_status(128 + WTERMSIG(status), 1);
		}
		pid = wait(&status);
	}
}

int	init_cmd(t_cmd *cmds, int *last_pid)
{
	int		curr_pipe[2];

	if (!cmds->cmd)
		return (ft_close(cmds->infile), ft_close(cmds->outfile), -2);
	if (cmds->next && cmds->next->cmd[0])
	{
		if (pipe(curr_pipe) == -1)
			return (ft_close(cmds->infile), -3);
		if (cmds->next->infile == -2 || cmds->next->infile == 0)
			cmds->next->infile = curr_pipe[0];
		else
			ft_close(curr_pipe[0]);
		if (cmds->outfile == -2 || cmds->outfile == 1)
			cmds->outfile = curr_pipe[1];
		else
			ft_close(curr_pipe[1]);
	}
	if (cmds->infile == -1)
		return (ft_close(cmds->outfile), set_status(1, 1), -2);
	if (cmds->outfile == -1)
		return (ft_close(cmds->infile), set_status(1, 1), -2);
	if ((cmds->outfile == -2 || cmds->outfile == 0) && !cmds->next)
		cmds->outfile = STDOUT_FILENO;
	*last_pid = 0;
	return (1);
}

int	run_cmd(t_cmd *cmd, t_shell **shell, char **paths, char **envp)
{
	int	old1;

	if (ft_is_builtin(cmd->cmd[0]) == 1 && cmd == (*shell)->cmds && !cmd->next)
	{
		old1 = dup(STDOUT_FILENO);
		if (cmd->outfile != STDOUT_FILENO)
		{
			dup2(cmd->outfile, STDOUT_FILENO);
			ft_close(cmd->outfile);
		}
		if (ft_strcmp(cmd->cmd[0], "exit") == 0)
			(dup2(old1, 1), ft_close(old1));
		set_status(run_builtin(cmd, shell, 1), 1);
		dup2(old1, STDOUT_FILENO);
		return (ft_close(old1), set_status(0, 0));
	}
	else if (ft_is_builtin(cmd->cmd[0]))
		return (set_status(0, 1), exec_child_builtin(cmd, shell, 0));
	else
	{
		set_status(0, 1);
		cmd->pathname = get_pathname(cmd->cmd[0], paths);
		return (exec_cmd(cmd, envp, shell));
	}
	return (0);
}

void	init_run_cmd(t_shell **shell, t_cmd *cmds, char ***envp, char ***paths)
{
	t_cmd	*head;
	int		i;

	head = (*shell)->cmds;
	if (head && !head->next)
	{
		i = 0;
		while (head->cmd[i])
		{
			if (!head->cmd[i + 1])
			{
				ft_update_env(&(*shell)->env, ft_strdup("_"),
					ft_strdup(head->cmd[i]));
				break ;
			}
			i++;
		}
	}
	*envp = get_envs((*shell)->env);
	*paths = get_paths((*shell));
	if (cmds && cmds->infile == -2)
		cmds->infile = STDIN_FILENO;
}

void	run_cmds(t_shell **shell)
{
	t_cmd	*cmds;
	char	**paths;
	char	**envp;
	int		result;

	if (!(*shell)->cmds)
		return ;
	cmds = (*shell)->cmds;
	init_run_cmd(shell, cmds, &envp, &paths);
	while (cmds)
	{
		result = init_cmd(cmds, &(*shell)->last_pid);
		if (result == -2)
		{
			cmds = cmds->next;
			continue ;
		}
		if (result == -3)
			break ;
		result = run_cmd(cmds, shell, paths, envp);
		if (result == -1)
			break ;
		cmds = cmds->next;
	}
	ft_cleanup(shell, paths, envp);
}
