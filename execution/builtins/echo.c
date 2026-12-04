/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 18:14:27 by aessaadi          #+#    #+#             */
/*   Updated: 2025/07/02 15:22:48 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	ft_is_n_arg(char *arg)
{
	int	i;

	if (arg[0] != '-' || !arg[1])
		return (0);
	i = 1;
	while (arg[i])
	{
		if (arg[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

char	*collect_msg(char **params, int i, int nl)
{
	char	*msg;
	char	*tmp;

	msg = NULL;
	while (params[i])
	{
		tmp = msg;
		msg = ft_strjoin(tmp, params[i]);
		free(tmp);
		if (params[i + 1])
		{
			tmp = msg;
			msg = ft_strjoin(tmp, " ");
			free(tmp);
		}
		i++;
	}
	if (nl == 1)
	{
		tmp = msg;
		msg = ft_strjoin(tmp, "\n");
		free(tmp);
	}
	return (msg);
}

int	ft_echo(char **params)
{
	int		i;
	int		nl;
	char	*msg;

	nl = 1;
	if (!params || !params[0] || !params[1])
		return (ft_putendl_fd("", 1), 0);
	i = 1;
	while (params[i])
	{
		if (ft_is_n_arg(params[i]) == 0)
			break ;
		i++;
	}
	if (i > 1)
		nl = 0;
	msg = collect_msg(params, i, nl);
	ft_putstr_fd(msg, 1);
	free(msg);
	return (0);
}
