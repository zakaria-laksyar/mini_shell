/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 09:33:08 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/08 17:06:57 by zalaksya         ###   ########.fr       */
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
void	expanding(t_token *data, t_env *env)
{
	while(data)
	{
		if (data->type == WORD && ft_check(data->value))
				data->value = expand_word(data->value, env);
		else if (data->type == IN_QOUTE && ft_check(data->value))
			data->value = expand_qouting_word(data->value, env);
		data = data->next;
	}
}
