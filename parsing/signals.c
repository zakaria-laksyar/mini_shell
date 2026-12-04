/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 14:43:00 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/04 08:30:02 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_signal(void)
{
	signal(SIGINT, handle_ctrl_c);
	signal(SIGQUIT, SIG_IGN);
}

void	handle_signal_heredoc(int s)
{
	g_sig = 2;
	(void)s;
	rl_on_new_line();
	ioctl(0, TIOCSTI, "\n");
}

int	handle_signals(int status)
{
	if (WTERMSIG(status) == SIGINT)
	{
		ft_putendl_fd("", 1);
		set_status(128 + SIGINT, 1);
	}
	else if (WTERMSIG(status) == SIGQUIT)
	{
		ft_putendl_fd("Quit (core dumped)", 1);
		set_status(128 + SIGQUIT, 1);
		return (0);
	}
	return (1);
}

void	handle_ctrl_c(int sign)
{
	if (sign == SIGINT)
	{
		while (waitpid(-1, NULL, WNOHANG) == 0)
			return ;
		g_sig = 2;
		rl_on_new_line();
		ioctl(0, TIOCSTI, "\n");
	}
}
