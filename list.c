/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/21 09:02:08 by zalaksya          #+#    #+#             */
/*   Updated: 2025/04/23 18:28:49 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"

static t_token	*ft_lstlast(t_token *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next != NULL)
	{
		lst = lst->next;
	}
	return (lst);
}

void	ft_lstdelone(t_token *lst, void (*del)(void*))
{
	if (!lst || !del)
		return ;
	else
	{
		del(lst->value);
		del((void *)lst->type);
		free (lst);
	}
}

void	ft_lstclear(t_token **lst, void (*del)(void*))
{
	t_token	*next_node;
	t_token	*curent_node;

	if (!lst || !*lst || !del)
		return ;
	curent_node = *lst;
	while (curent_node)
	{
		next_node = curent_node->next;
		ft_lstdelone(curent_node, del);
		curent_node = next_node;
	}
	*lst = NULL;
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
		temp->next = new;
}