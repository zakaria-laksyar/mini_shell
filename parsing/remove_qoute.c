/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove_qoute.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 11:15:40 by zalaksya          #+#    #+#             */
/*   Updated: 2025/06/29 08:23:19 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static char	*ft_handle(char *str, int *i, int flag)
{
	char	*tmp;
	char	*new_str;
	char	*str1;
	char	*str2;
	int		start;

	str1 = ft_strndup(str, *i);
	start = *i + 1;
	return_qoute(str, i, str[*i]);
	str2 = ft_strndup(&str[start], *i - start);
	new_str = ft_strjoin(str1, str2);
	free(str1);
	free(str2);
	str2 = NULL;
	str2 = ft_strndup(&str[*i + 1], ft_strlen(&str[*i + 1]));
	tmp = ft_strjoin(new_str, str2);
	free(str2);
	free(new_str);
	new_str = tmp;
	(*i)--;
	if (flag)
		free(str);
	return (new_str);
}

void	check_pecial_chracter(char *str, int flag)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (ft_is_special_character(str[i]) || str[i] == '"' || str[i] == '\'')
			str[i] = str[i] * -1;
		if (flag == 1 && (str[i] == ' ' || str[i] == '\t'))
			str[i] = str[i] * -1;
		i++;
	}
}

int	calculate_str_lenght(char *line)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (line[i])
	{
		if (line[i] != '"' && line[i] != '\'')
			j++;
		if (line[i] == '"' || line[i] == '\'')
			j += skip_qoute(line, &i, line[i]);
		if (!line[i])
			break ;
		i++;
	}
	return (j);
}

char	*remove_qoutes(char *str, int flag)
{
	int	i;

	i = 0;
	if (!ft_strcmp(str, "''") || !ft_strcmp(str, "\"\""))
	{
		if (flag)
			free(str);
		return (ft_strdup(""));
	}
	while (str[i])
	{
		if (str[i] == '"' || str[i] == '\'')
		{
			str = ft_handle(str, &i, flag);
			if (!ft_strcmp(str, "''") || !ft_strcmp(str, "\"\""))
				return (free(str), ft_strdup(""));
			continue ;
			if (!str || !str[i])
				break ;
		}
		if (str[i])
			i++;
	}
	return (str);
}

void	remove_qoutes_from_list(t_token	*data)
{
	while (data)
	{
		if (data->type == HEREDOC && (ft_check(data->next->value, '"')
				|| ft_check(data->next->value, '\'')))
			data->next->heredoc_flag = 1;
		if (ft_check(data->value, '"') || ft_check(data->value, '\''))
			data->value = remove_qoutes(data->value, 1);
		data = data->next;
	}
}
