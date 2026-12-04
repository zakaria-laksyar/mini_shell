/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/21 09:02:08 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/04 08:27:45 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	skip_qoute(char *str, int *i, char c)
{
	int	j;

	j = 0;
	(*i)++;
	if (!str[*i])
		return (1);
	while (str[*i])
	{
		if (str[*i] == c)
			break ;
		if (str[*i])
			(*i)++;
		j++;
	}
	return (j);
}

t_token	*ft_lstlast(t_token *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next)
	{
		lst = lst->next;
	}
	return (lst);
}

t_token	*ft_lstnew(char *value, t_type type)
{
	t_token		*data;

	data = malloc(sizeof(t_token));
	if (!data)
		return (NULL);
	data->type = type;
	data->value = ft_strdup(value);
	data->next = NULL;
	data->prev = NULL;
	data->flag2 = 0;
	data->heredoc_flag = 0;
	data->heredoc_fd = -2;
	data->flag1 = 0;
	data->flag = 0;
	return (data);
}

void	ft_lstadd_back(t_token **lst, t_token *new)
{
	t_token	*temp;

	if (!lst || !new)
		return ;
	temp = ft_lstlast(*lst);
	if (!temp)
		*lst = new;
	else
	{
		temp->next = new;
		new->prev = temp;
	}
}
