/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_qouting_word.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 16:50:31 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/13 09:31:32 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"

int valid_name_variable(char c)
{
	return ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_' );
}

int count_dolare(char *str, int *i, int *start)
{
	int k = 0;
	while(str[*i] && str[*i] == '$')
	{
		(*i)++;
		k++;
	}
	*start = *i;
	while(str[*i] && valid_name_variable(str[*i]))
		(*i)++;
	return (k);
}

char *expand_qouting_word(char *str, t_env *env)
{
	char	*new_str;
	int	i;
	char *line;
	char	*s;
	int	end;
	int	count;
	int	start;

	i = 0;
	count = 0;
	start = 0;
	line = NULL;
	end = 0;
	new_str = NULL;
	while (str[i])
	{
	 	if (str[i] == '\'')
			return_qoute(str, &i, str[i]);
		else if (str[i] == '"')
		{
			if (str[i] == '$')
			{
				count = count_dolare(str, &i, &start);
				if (count % 2 != 0)
				{
					start--;
					char *line = ft_strndup(&str[start], i - start);
					if (ft_strlen(line) == 1)
					{
						free(line);
						break ;
					}
					line++;
					s = expand_line(&line, env);
					free(line - 1);
					int end = i;
					new_str = join_command(str, s, end, start);
					free(str);
					free(s);
					str = new_str;
					if (!str)
						break;
					i = start;
				}
				else
					i = start;
			}
		}
		else
		{
			if (str[i] == '$')
			{
				count = count_dolar(str, &i, &start);
				if (count % 2 != 0)
				{
					start--;
					line = ft_strndup(&str[start], i - start);
					if (ft_strlen(line) == 1)
					{
						free(line);
						break ;
					}
					line++;
					s = expand_line(&line, env);
					free(line - 1);
					int end = i;
					if (s)
						i = ft_strlen(s);
					else
						i = start;
					new_str = join_command(str, s, end, start);
					free(s);
					free(str);
					str = new_str;
					if (!str)
						break;
					continue;
				}
				else
					i = start;
			}
		}
		if (str[i])
			i++;
	}
	return (str);
}
