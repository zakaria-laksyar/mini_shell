/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mini_shell.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 14:41:54 by zalaksya          #+#    #+#             */
/*   Updated: 2025/04/22 21:27:07 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINI_SHELL_H
#define MINI_SHELL_H


#include "unistd.h"
#include "string.h"
#include "stdlib.h"
#include "readline/readline.h"
#include "readline/history.h"

typedef enum e_type
{
    PIPE,//   0
    WORD,//   1
    QOUTE_WORD,//   1
    R_OUT,//  2
    R_IN,//   3
    AEPPEND,//4
    HERDOK//  5
}	t_type;

typedef struct s_token
{
    t_type type;
    char *value;
    struct s_token *next;    
} t_token;

typedef struct s_shell
{
	t_token *type;	
} t_shell;

char	**ft_split(char const *s);
char	*ft_strdup(const char *s1);
int		ft_strcmp(char *s1, char *s2);
t_token	*ft_lstnew(char *value, t_type t_type);
void	ft_lstadd_back(t_token **lst, t_token *new);
char	*ft_strndup(char const *str, size_t len);
#endif
