/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 18:15:19 by aessaadi          #+#    #+#             */
/*   Updated: 2025/06/26 15:02:57 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static int	check_sign(char *str, int *s)
{
	int	i;

	i = 0;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			*s = -1;
		i++;
	}
	return (i);
}

static int	exit_check_ovf(const char *str)
{
	char		*tmp;
	int			i;
	int			s;
	long long	num;

	tmp = ft_strtrim(str, " \t");
	s = 1;
	num = 0;
	i = check_sign(tmp, &s);
	while (tmp[i])
	{
		if (num > LLONG_MAX / 10)
			return (free(tmp), 1);
		if (num == LLONG_MAX / 10)
		{
			if ((s == 1 && (tmp[i] - '0') > 7)
				|| (s == -1 && (tmp[i] - '0') > 8))
				return (free(tmp), 1);
		}
		num = num * 10 + (tmp[i] - '0');
		i++;
	}
	return (free(tmp), 0);
}

static int	is_valid_n(const char *str)
{
	char	*tmp;
	int		i;

	tmp = ft_strtrim(str, " \t");
	i = 0;
	if (tmp[i] == '+' || tmp[i] == '-')
		i++;
	if (!tmp[i])
		return (free(tmp), 0);
	while (tmp[i])
	{
		if (!ft_isdigit(tmp[i]))
			return (free(tmp), 0);
		i++;
	}
	if (exit_check_ovf(str))
		return (free(tmp), 0);
	return (free(tmp), 1);
}

int	ft_exit(char **args, t_shell **shell, int print)
{
	int	status;

	if (print == 1)
		printf("exit\n");
	if (!args[1])
	{
		free_shell(shell);
		exit(set_status(0, 0));
	}
	if (!is_valid_n(args[1]))
	{
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(args[1], 2);
		ft_putstr_fd(": numeric argument required\n", 2);
		free_shell(shell);
		exit(2);
	}
	if (args[2])
		return (ft_putstr_fd("minishell: exit: too many arguments\n", 2), 1);
	status = ft_atoi(args[1]);
	free_shell(shell);
	exit(status);
	return (status);
}
