/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/21 09:02:08 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/11 09:52:50 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_shell.h"
int	ft_lstsize(t_token *lst)
{
	int	i;

	i = 0;
	while (lst)
	{
		if(lst->type == PIPE)
			i++;
		lst = lst->next;
	}
	return (i);
}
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
		temp-> next = new;
		new-> prev = temp;
	}
}


t_cmd	*ft_last(t_cmd *lst)
{
	if (!lst)
		return (NULL);
	while (lst && lst->next)
	{
		lst = lst->next;
	}
	return (lst);
}
t_cmd *ft_new(t_input *input)
{
	t_cmd		*data;

	data = malloc(sizeof(t_cmd));
	if (!data)
		return (NULL);
	data->cmd = input->cmd;
	data->infile = input->infile;
	data->outfile = input->outfile;
	data->env = input->env;
	data->next = NULL;
	return (data);
}

void	ft_add_back(t_cmd **lst, t_cmd *new)
{
	t_cmd	*last;

	if (!lst || !new)
		return ;
	last = ft_last(*lst);
	if (!last)
		*lst = new;
	else
		last->next = new;
}
t_env	*ft_env_las(t_env *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next != NULL)
	{
		lst = lst->next;
	}
	return (lst);
}
t_env *ft_env_new(char **value)
{
	t_env		*data;

	data = malloc(sizeof(t_env));
	if (!data)
	    return (NULL);
	if (value[0])
		data->key = ft_strdup(value[0]);
	else
		ft_strdup("");
	if (value[1])
		data->value = ft_strdup(value[1]);
	else
		ft_strdup("");
	data-> next = NULL;
	return (data);
}

void	ft_env_addback(t_env **lst, t_env *new)
{
	t_env	*temp;

	if (!lst || !new)
		return ;
	temp = ft_env_las(*lst);
	if (!temp)
		*lst = new;
	else
		temp-> next = new;
}