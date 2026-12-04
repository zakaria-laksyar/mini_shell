/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_list.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 18:15:38 by zalaksya          #+#    #+#             */
/*   Updated: 2025/06/26 16:03:23 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	extaract_command(t_cmd **cmd, t_token *data, t_input *input)
{
	int		i;

	i = 0;
	input->cmd = malloc(sizeof(char *) * (input->count + 1));
	if (!input->cmd)
		return (0);
	while (i < input->count)
	{
		if (simple_check(data))
		{
			data = data->next;
			data = data->next;
		}
		input->cmd[i++] = ft_strdup(data->value);
		data = data->next;
	}
	input->cmd[i] = NULL;
	ft_add_back(cmd, ft_new(input, &input->count));
	free_ar(input->cmd);
	free(input);
	return (1);
}

void	handle_index(int *index, char *expanded, int start)
{
	if (expanded)
		*index = start + ft_strlen(expanded);
	else
		*index = start;
	free(expanded);
}

t_cmd	*ft_new(t_input *input, int *count)
{
	int		i;
	t_cmd	*data;

	i = 0;
	data = malloc(sizeof(t_cmd));
	if (!data)
		return (NULL);
	data->cmd = malloc(sizeof(char *) * (*count + 1));
	if (!data->cmd)
		return (free(data), NULL);
	while (i < *count)
	{
		data->cmd[i] = ft_strdup(input->cmd[i]);
		i++;
	}
	data->cmd[i] = NULL;
	data->pathname = NULL;
	data->infile = input->infile;
	data->outfile = input->outfile;
	data->next = NULL;
	*count = 0;
	return (data);
}

t_cmd	*ft_last(t_cmd *lst)
{
	if (!lst)
		return (NULL);
	while (lst && lst->next)
		lst = lst->next;
	return (lst);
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
