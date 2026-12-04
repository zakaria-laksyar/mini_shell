/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers3.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 17:04:54 by aessaadi          #+#    #+#             */
/*   Updated: 2025/07/01 13:03:49 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	get_key(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '=')
			break ;
		if (str[i] == '+')
			break ;
		i++;
	}
	return (i);
}

void	export_to_env(char *str, t_env **head, int append)
{
	int		i;
	char	*key;
	char	*value;
	char	*oldvalue;

	value = NULL;
	i = get_key(str);
	key = ft_substr(str, 0, i);
	oldvalue = ft_get_var(key, *head);
	if (append == 1)
	{
		if (str[i] != '=' && oldvalue)
		{
			free(key);
			return ;
		}
		if (str[i] != '=')
			value = NULL;
		else
			value = ft_strdup(&str[i + 1]);
	}
	else if (append == 2)
		value = ft_strjoin(oldvalue, &str[i + 2]);
	if (key)
		ft_update_env(head, key, value);
}

int	ft_check_key(char *str)
{
	int	i;

	i = 1;
	if (!ft_isalpha(str[0]) && str[0] != '_')
		return (0);
	while (str[i])
	{
		if (str[i] == '+' && str[i + 1] && str[i + 1] == '=')
			return (2);
		if (str[i] == '=')
			return (1);
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

int	sort_export(t_env *head)
{
	t_env	*tmp;
	t_env	*curr;
	int		len;

	len = 0;
	tmp = head;
	while (head)
	{
		curr = tmp;
		head->sid = 0;
		while (curr)
		{
			if (ft_strcmp(head->key, curr->key) > 0)
				head->sid++;
			curr = curr->next;
		}
		head = head->next;
		len++;
	}
	return (len);
}

char	*ft_strrchr(const char *s, int c)
{
	char	ch;
	char	*last_pos;

	ch = (char) c;
	last_pos = NULL;
	while (*s)
	{
		if (*s == ch)
			last_pos = (char *) s;
		s++;
	}
	if (ch == '\0')
		return ((char *)s);
	return (last_pos);
}
