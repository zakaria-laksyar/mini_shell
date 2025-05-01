/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mini_shell.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 14:41:54 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/01 19:03:55 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINI_SHELL_H
#define MINI_SHELL_H


#include "unistd.h"
#include "fcntl.h"
#include "string.h"
#include "stdlib.h"
#include "readline/readline.h"
#include "readline/history.h"


typedef struct s_env
{
	char *key;
	char  *value;
	struct s_env *next;
} t_env;


typedef enum e_type
{
	IN_D_QOUTE,
	IN_S_QOUTE,
	PIPE,
	WORD,
	R_OUT, //  >
	R_IN, //   <
	APPEND,
	HEREDOK
}	t_type;

typedef struct s_token
{
	int index;
	char **cmd;
	t_type type;
	char *value;
	struct s_token *next;  
	struct s_token *prev;  
} t_token;

// typedef struct s_shell
// {
// 	int		exit_status;
// 	t_cmd	*cmd;
// 	t_env	*env;
// }	t_shell;

typedef struct s_file
{
	char	*file;
	int		is_heredoc;
}	t_infile;


typedef struct s_cmd
{
	char 	*string;
	char	**cmd;
	int		infile;
	int		outfile;
	t_env	env;
	struct s_cmd	*next;
}	t_cmd;

// typedef struct s_shell
// {
// 	char	**cmd;
// 	int		infile;
// 	int		outfile;
// 	t_shell	*next;
// }	t_shell;

typedef struct s_tree
{
	t_type			type;
	char			*value;// "|" ls -l
	struct s_tree	*left;
	struct s_tree	*right;
}	t_tree;

// char	**ft_split(char const *s);
char	*ft_strdup(const char *s1);
int		ft_strcmp(char *s1, char *s2);
t_token	*ft_lstnew(char *value, t_type t_type);
int		ft_strlen(const char *str);
void	ft_lstadd_back(t_token **lst, t_token *new);
char	*ft_strndup(char const *str, size_t len);
t_token	*ft_lstlast(t_token *lst);
t_cmd *ft_new(char **value);
char	**ft_split(char const *s, char c);
int		ft_lstsize(t_token *lst);
void	ft_add_back(t_cmd **lst, t_cmd *new);
void	ft_env_addback(t_env **lst, t_env *new);
t_env *ft_env_new(char **value);
t_env	*ft_env_las(t_env *lst);

#endif
