/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 09:33:08 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/13 13:32:44 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"

int	ft_check(char *str)
{
	int i;

	i = 0;
   	while(str[i])
	{
		if (str[i] == '$')
			return (1);
		i++;
	}
	return (0);
}

char	*expand_heredoc(char *str)
{
	char *line = NULL;
	char *new_str = NULL;
	int start = 0;
	int count = 0;
	int i = 0;
	while(str[i])
	{
		if (str[i] == '$')
		{
			count = count_dolar(str, &i, &start);
			if ((str[i] == '"' || str[i]== '\'') && count % 2)
			{
				start = start - 1;
				line = ft_strndup(str, start);
				start = start + 1;
				new_str = ft_strjoin(line, new_str);
				free(line);
				line = ft_strndup(&str[start], i - start);
				new_str = ft_strjoin(line, new_str);
				free(line);
				line = ft_strndup(&str[i], ft_strlen(&str[i]));
				new_str = ft_strjoin(new_str, line);
				free(line);
				str = new_str;
			}
			else
				i = start;
		}
		if (str[i])
			i++;
	}
	return (str);
}

void	expanding(t_token *data, t_env *env)
{
	while(data)
	{
		if (data->type == HEREDOC)
		{
			data = data->next;
			data->value = expand_heredoc(data->value);
			data = data->next;
		}
		if (!data)
			break;
		else if ((data->type == IN_QOUTE || data->type == WORD ) && ft_check(data->value))
			data->value = expand_qouting_word(data->value, env);
		data = data->next;
	}
}
