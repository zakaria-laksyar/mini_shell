/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_qouting_word.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 16:50:31 by zalaksya          #+#    #+#             */
/*   Updated: 2025/06/26 14:54:37 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*get_exit_status(char *str, int *i, int start)
{
	char	*buffer;
	char	*status;

	status = ft_itoa(set_status(0, 0));
	buffer = join_command(str, status, *i + 1, start);
	free(status);
	return (buffer);
}

char	*process_expansion(char *str, int *i, t_env *env, int start)
{
	char	*line;
	char	*expanded;
	char	*new_str;

	line = NULL;
	line = ft_strndup(&str[start], *i - start);
	if (!line || (ft_strlen(line) == 1))
		return (free(line), str);
	line++;
	if (*line >= '0' && *line <= '9')
	{
		line++;
		expanded = ft_strdup(line);
		free(line - 2);
	}
	else
	{
		expanded = expand_line(&line, env);
		free(line - 1);
	}
	new_str = join_command(str, expanded, *i, start);
	handle_index(i, expanded, start);
	return (new_str);
}

char	*handle_unquoted_var(char *str, int *i, t_env *env)
{
	int	flag;
	int	start;

	start = 0;
	flag = 0;
	while (str[*i] && str[*i] != '"' && str[*i] != '\'')
	{
		if (str[*i] == '$')
			str = prossesing(str, i, env);
		else
			(*i)++;
	}
	return (str);
}

char	*handle_special_chars(char *str, int *i, t_env *env)
{
	if (str[*i] == '\'')
		return_qoute(str, i, str[*i]);
	else if (str[*i] == '"')
		str = handle_dquotes(str, i, env);
	else if ((str[*i] == '>' && str[*i + 1] == '>')
		|| (str[*i] == '<' && str[*i + 1] == '<'))
		ft_skip(str, i, 0);
	else if (str[*i] == '>' || str[*i] == '<')
		ft_skip(str, i, 1);
	else if (str[*i] != '"' && str[*i] != '\''
		&& str[*i + 1] == '=' && str[*i + 2] == '$')
		env->flag = 1;
	return (str);
}

char	*expand_qouting_word(char *str, t_env *env)
{
	int	i;

	i = 0;
	while (str && str[i])
	{
		str = handle_special_chars(str, &i, env);
		if (str && str[i] == '$')
		{
			str = handle_unquoted_var(str, &i, env);
			continue ;
		}
		if (str && str[i])
			i++;
	}
	return (str);
}
