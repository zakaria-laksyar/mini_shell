/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/20 07:58:27 by zalaksya          #+#    #+#             */
/*   Updated: 2025/06/26 14:53:37 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*count_and_join(char *str, int *i)
{
	int	count;
	int	start;

	count = 0;
	while (str[*i] && str[*i] == '$')
	{
		(*i)++;
		count++;
	}
	if (count % 2 != 0)
	{
		if (str[*i] == '"' || str[*i] == '\'')
		{
			start = *i - 1;
			str = join_command(str, NULL, *i, *i - 1);
			*i = start;
			return_qoute(str, i, str[*i]);
		}
	}
	return (str);
}

char	*prossesing(char *str, int *i, t_env *env)
{	
	int	flag;
	int	start;
	int	count;

	start = 0;
	flag = 0;
	count = count_dolar(str, i, &start, &flag);
	if (count % 2 != 0)
	{
		start--;
		if (flag)
		{
			str = join_command(str, NULL, *i, start);
			(*i)--;
			flag = 0;
		}
		else if (str[*i] == '?')
			str = get_exit_status(str, i, start);
		else
			str = process_expansion(str, i, env, start);
	}
	else
		*i = start;
	return (str);
}

char	*handle_dquotes(char *str, int *i, t_env *env)
{
	int	start;
	int	count;

	(*i)++;
	while (str[*i] && str[*i] != '"')
	{
		if (str[*i] == '$')
		{
			count = count_dolar(str, i, &start, &count);
			if (count % 2 != 0)
			{
				start--;
				if (str[*i] == '?')
					str = get_exit_status(str, i, start);
				else
					str = process_expansion(str, i, env, start);
			}
			else
				*i = start;
		}
		else
			(*i)++;
	}
	return (str);
}
