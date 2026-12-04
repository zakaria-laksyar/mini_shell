/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_word.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 16:48:21 by zalaksya          #+#    #+#             */
/*   Updated: 2025/06/26 14:56:47 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	valid_variable_name(char c)
{
	return ((c >= '0' && c <= '9')
		|| (c >= 'A' && c <= 'Z')
		|| (c >= 'a' && c <= 'z')
		|| c == '_');
}

int	count_dolar(char *str, int *i, int *start, int *flag)
{
	int	k;

	k = 0;
	while (str[*i] && str[*i] == '$')
	{
		(*i)++;
		k++;
	}
	*start = *i;
	if (str[*i] == '"' || str[*i] == '\'')
		*flag = 1;
	while (str[*i] && valid_variable_name(str[*i]))
		(*i)++;
	return (k);
}

char	*expand_line(char **line, t_env *env)
{
	int		flag;
	char	*str;

	if (!env)
		return (NULL);
	flag = env->flag;
	env->flag = 0;
	str = NULL;
	while (env)
	{
		if (!ft_strcmp(env->key, *line))
		{
			if (env->value)
			{
				str = ft_strdup(env->value);
				check_pecial_chracter(str, flag);
			}
			else
				str = NULL;
			return (str);
		}
		env = env->next;
	}
	return (NULL);
}

char	*join_command(char *str, char *s, int end, int start)
{
	int		flag;
	char	*save;
	char	*line;
	char	*tmp;

	flag = 0;
	save = NULL;
	line = NULL;
	if (!s)
	{
		s = ft_strdup("");
		flag = 1;
	}
	line = ft_strndup(str, start);
	save = ft_strjoin(line, s);
	if (flag)
		free(s);
	free(line);
	line = ft_strndup(&str[end], ft_strlen(&str[end]));
	tmp = ft_strjoin(save, line);
	free(save);
	free(str);
	free(line);
	return (tmp);
}

char	*expand_word(char *str, t_env *env)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$')
			str = handle_unquoted_var(str, &i, env);
		if (!str[i])
			break ;
		i++;
	}
	return (str);
}
