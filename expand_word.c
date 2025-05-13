/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_word.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 16:48:21 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/13 11:35:39 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"

int valid_variable_name(char c)
{
	return ((c >= '0' && c <= '9') ||
			(c >= 'A' && c <= 'Z') ||
			(c >= 'a' && c <= 'z') ||
			c == '_');
}
int count_dolar(char *str, int *i, int *start)
{
	int k = 0;
	while(str[*i] && str[*i] == '$')
	{
		(*i)++;
		k++;
	}
	*start = *i;
	while(str[*i] && valid_variable_name(str[*i]))
		(*i)++;
	return (k);
}
char	*expand_line(char **line, t_env *env)
{
	char *str = NULL;
	while(env)
	{
		if (!ft_strcmp(env->key, *line))
		{
			str = ft_strdup(env->value);
			return (str);
		}
		env = env->next;
	}
	return (NULL);
}

char	*join_command(char *str, char *s, int end, int start)
{
	char *save;
	char *line;
	char *tmp;

	save = NULL;
	line = NULL;
	if (!s)
		ft_strdup("");
	line = ft_strndup(str, start);
	save = ft_strjoin(line, s);
	free(line);
	line = ft_strndup(&str[end], ft_strlen(&str[end]));
	tmp = ft_strjoin(save, line);
	free(save);
	free(line);
	return (tmp);
}  

char	*expand_word(char *str, t_env *env)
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
	while (str && str[i])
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
				end = i;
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
		if (str[i])
			i++;
	}
	return (str);
}
