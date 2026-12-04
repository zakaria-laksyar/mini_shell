/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 18:16:16 by aessaadi          #+#    #+#             */
/*   Updated: 2025/06/25 19:39:08 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	print_export_line(t_env *head, int id)
{
	t_env	*node;

	node = NULL;
	while (head)
	{
		if (head->sid == id)
		{
			node = head;
			break ;
		}
		head = head->next;
	}
	if (node && ft_strcmp(node->key, "_") != 0)
	{
		ft_putstr_fd("declare -x ", 1);
		ft_putstr_fd(node->key, 1);
		if (node->value)
		{
			ft_putstr_fd("=\"", 1);
			ft_putstr_fd(node->value, 1);
			ft_putstr_fd("\"", 1);
		}
		ft_putstr_fd("\n", 1);
	}
}

int	verify_export(char **args, t_env *head)
{
	int	len;
	int	i;

	if (!args[1])
	{
		len = sort_export(head);
		i = 0;
		while (i < len)
		{
			print_export_line(head, i);
			i++;
		}
		return (0);
	}
	return (1);
}

int	ft_export(char **args, t_env **head)
{
	int	i;
	int	append;
	int	errors;

	if (!args && !head)
		return (1);
	if (verify_export(args, *head) == 0)
		return (0);
	i = 1;
	errors = 0;
	while (args[i])
	{
		append = ft_check_key(args[i]);
		if (append == 0)
		{
			errors++;
			export_error(args[i]);
		}
		else
			export_to_env(args[i], head, append);
		i++;
	}
	if (errors > 0)
		return (1);
	return (0);
}
