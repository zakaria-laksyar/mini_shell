/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 09:33:08 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/07 20:37:25 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"

int valid_variable_name(char c)
{
	return ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_');
}
void expand_qouting_word(char **str)
{
	(void)str;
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
	printf("line :%s\n", *line);
	while(env)
	{
		if (!ft_strcmp(env->key, *line))
		{
			printf("env : %s\n", env->value);
			str = ft_strdup(env->value);
			printf("line :%s\n", str);
			return (str);
		}
		env = env->next;
	}
	return (NULL);	
}
void	expand_word(char *str, t_env *env)
{
	int	i;
	int	count;
	int start = 0;
	i = 0;
	count = 0;
	while (str[i])
	{
		if (str[i] == '$')
		{
			count = count_dolar(str, &i, &start);
			if (count % 2 != 0)
			{
				start--;
				printf("start : %d\n", start);
				
				char *line = ft_strndup(&str[start], i - start);
				char *tmp = ft_strdup(line);
				tmp++;
				char *s = expand_line(&tmp, env);
			}
			continue;
		}
		// if (!str[i])
		// 	break;
		// // else
		// 	int start = i;
		// 	i++;
		// 	while(str[i] && valid_variable_name(str[i]))
		// 		i++;

		i++;	
	}
}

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
void	expanding(t_token *data, t_env *env)
{
	while(data)
	{
		if (data->type == WORD && ft_check(data->value))
			expand_word(data->value, env);
		else if (data->type == IS_IN_QOUTE && ft_check(data->value))
			expand_qouting_word(&data->value);
		data = data->next;
	}
}
