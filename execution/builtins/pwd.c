/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aessaadi <aessaadi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 18:13:35 by aessaadi          #+#    #+#             */
/*   Updated: 2025/06/21 20:03:27 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*ft_hpwd(char *str, int flg)
{
	static char	*pwd;

	if (flg == -1)
		return (free(pwd), NULL);
	if (str)
	{
		free(pwd);
		pwd = ft_strdup(str);
	}
	if (flg == 1)
		return (pwd);
	if (flg == 2)
		ft_putendl_fd(pwd, 1);
	return (NULL);
}

int	ft_pwd(void)
{
	char	*pwd;

	pwd = getcwd(NULL, 0);
	if (!pwd)
	{
		return (ft_hpwd(NULL, 2), 1);
	}
	ft_putendl_fd(pwd, 1);
	free(pwd);
	return (0);
}
