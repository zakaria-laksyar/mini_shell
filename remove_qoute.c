/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove_qoute.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 11:15:40 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/10 18:03:14 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"

void	skip_qoute(char *str, int *i, char c)
{
	while(str[*i])
	{
		if (str[*i] == c)
			break ;
		if(str[*i])
			(*i)++;
	}
}
int	in_qoute(char *str, char **new_str, int *i, char c)
{
	int start;
	(*i)++;
	if(!str[*i])
		return 0;
	start = *i;
	skip_qoute(str , i, c);
	if (*new_str)
		*new_str =  ft_strjoin(*new_str ,ft_strndup(&str[start], *i - start));
	else
		*new_str = ft_strndup(&str[start], *i - start);
	return (1);
}

void in_word(char *str, char **new_str, int *i)
{
	int	start;

	start = *i;
	while (str[*i] && str[*i] != '"' && str[*i] != '\'')
		(*i)++;
	if (*new_str)
		*new_str =  ft_strjoin(*new_str ,ft_strndup(&str[start], *i - start));
	else
		*new_str = ft_strndup(&str[start], *i - start);
}
char *handle_qoute(char *str)
{
	char	*new_str;
	int		i;

	i = 0;
	new_str = NULL;
	while (str[i])
	{
		if(str[i] == '"' || str[i] == '\'')
			in_qoute(str, &new_str, &i, str[i]);
		else
		{
			in_word(str, &new_str, &i);
			continue;
		}
		if (str[i])
			i++;
	}
	return(new_str);
}

void	remove_qoutes(t_token *data)
{
	char *line;
	
	line = NULL;
	while(data)
	{
		if (data->type == IN_QOUTE || data->type == HAVE_QOUTE)
		{
			line = handle_qoute(data->value);
			free(data->value);
			data->value = line;
		}
		data = data->next;
	}
}