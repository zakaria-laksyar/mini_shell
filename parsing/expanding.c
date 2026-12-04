/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 09:33:08 by zalaksya          #+#    #+#             */
/*   Updated: 2025/06/27 08:24:12 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_check(char *str, char c)
{
	int	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			return (1);
		i++;
	}
	return (0);
}

void	check_data(t_cmd *data)
{
	char	c;
	int		i;
	int		j;

	while (data)
	{
		i = 0;
		while (data->cmd[i])
		{
			j = 0;
			while (data->cmd[i][j])
			{
				c = data->cmd[i][j];
				if (ft_is_special_character(c * -1) || c * -1 == '"'
					|| c * -1 == '\'' || c * -1 == ' ' || c * -1 == '\t')
					data->cmd[i][j] = data->cmd[i][j] * -1;
				j++;
			}
			i++;
		}
		data = data->next;
	}
}

void	ft_skip(char *str, int *i, int flag)
{
	if (flag)
		(*i)++;
	else
		*i += 2;
	while (str[*i] && ft_is_whitespace(str[*i]))
		(*i)++;
	while (str[*i])
	{
		if (str[*i] == '"' || str[*i] == '\'')
			return_qoute(str, i, str[*i]);
		if (!str[*i] || ft_is_whitespace(str[*i]))
			break ;
		(*i)++;
	}
}

char	*expand_delimeter(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$')
		{
			str = count_and_join(str, &i);
			if (!str[i])
				break ;
		}
		else
			i++;
	}
	return (str);
}

char	*expanding(char **line, t_env *env)
{
	char	*str;

	str = NULL;
	if (ft_check(*line, '$'))
		str = expand_qouting_word(*line, env);
	else
	{
		str = ft_strdup(*line);
		free(*line);
	}
	return (str);
}
