/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/21 09:02:08 by zalaksya          #+#    #+#             */
/*   Updated: 2025/04/27 11:56:13 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"

t_token	*ft_lstlast(t_token *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next != NULL)
	{
		lst = lst->next;
	}
	return (lst);
}

t_token *ft_lstnew(char *value, t_type type)
{
	t_token		*data;

	data = malloc(sizeof(t_token));
	if (!data)
	    return (NULL);
    data->type = type;
    data->value = ft_strdup(value);
	data-> next = NULL;
	data-> prev = NULL;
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
t_token *ft_new(char *value, t_type type)
{
	t_token		*data;

	data = malloc(sizeof(t_token));
	if (!data)
	    return (NULL);
    data->value = ft_strdup(value);
	data-> next = NULL;
	data-> prev = NULL;
	return (data);
}

void	ft_add_back(t_token **lst, t_token *new)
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
