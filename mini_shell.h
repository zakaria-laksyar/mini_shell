/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mini_shell.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 14:41:54 by zalaksya          #+#    #+#             */
/*   Updated: 2025/05/12 10:20:31 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINI_SHELL_H
#define MINI_SHELL_H

#include "stdio.h"
#include "unistd.h"
#include "signal.h"
#include "fcntl.h"
#include "string.h"
#include "stdlib.h"
#include "readline/readline.h"
#include "readline/history.h"

#define BUFFER_SIZE 100
typedef struct s_env
{
	char *key;
	char  *value;
	struct s_env *next;
} t_env;


typedef enum e_type
{
	HAVE_QOUTE,
	IN_QOUTE,
	INFILE,
	OUTFILE,
	PIPE,
	WORD,
	R_OUT, //  >
	R_IN, //   <
	APPEND,
	HEREDOC                                                          
}	t_type;

typedef struct s_token
{
	t_type type;
	char *value;
	struct s_token *next;
	struct s_token *prev;
} t_token;

typedef struct s_input
{
	t_env  *env;
	char **cmd;
	int infile;
	int outfile;
	struct s_input *next;
} t_input;

typedef struct s_cmd
{
	char	*pathname;
	char	**cmd;
	int		infile;
	int		outfile;
	t_env	*env;
	struct s_cmd	*next;
}	t_cmd;


void	create_execute_struct(t_token **data, t_cmd **cmd, t_env *env);
char	*ft_substr(char const *s, unsigned int start, size_t len);
char	*join_command(char *str, char **s, int end, int start);
void	ft_lstadd_back(t_token **lst, t_token *new);
char	*expand_qouting_word(char *str, t_env *env);
void	parse_envirement(t_env **env, char **enve);
int		count_dolar(char *str, int *i, int *start);
char	*ft_strndup(char const *str, size_t len);
void	ft_env_addback(t_env **lst, t_env *new);
int		tokenazation(t_token **data, char *str);
int		return_qoute(char *str, int *i, char c);
t_token	*ft_lstnew(char *value, t_type t_type);
char	*ft_strjoin(char *s1, const char *s2);
char	*expand_line(char **line, t_env *env);
int		ft_heredoc(char *limiter, t_env *env);
void	ft_add_back(t_cmd **lst, t_cmd *new);
void	expanding(t_token *data, t_env *env);
char	*expand_word(char *str, t_env *env);
char	**ft_split(char const *s, char c);
int		ft_strcmp(char *s1, char *s2);
void	remove_qoutes(t_token *data);
int		ft_strlen(const char *str);
char	*ft_strdup(const char *s1);
t_token	*ft_lstlast(t_token *lst);
t_env	*ft_env_new(char **value);
int		ft_lstsize(t_token *lst);
t_env	*ft_env_las(t_env *lst);
t_cmd	*ft_new(t_input *input);
char	*get_next_line(int fd);
int		ft_check(char *str);
char	*ft_itoa(int n);

#endif
