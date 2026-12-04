/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 19:48:28 by aessaadi          #+#    #+#             */
/*   Updated: 2025/04/27 13:09:32 by aessaadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <unistd.h>
# include <limits.h>
# include <stdlib.h>
# include <stdio.h>
# include <stdint.h>
# include <fcntl.h>
# include <signal.h>
# include <wait.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <dirent.h>
# include <sys/ioctl.h>

extern int	g_sig;

typedef struct s_env
{
	int				flag;
	int				sid;
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

typedef enum e_type
{
	IN_QOUTE,
	PIPE,
	WORD,
	R_OUT,
	R_IN,
	APPEND,
	HEREDOC
}	t_type;

typedef struct s_token
{
	int				flag;
	int				heredoc_flag;
	int				heredoc_fd;
	int				flag1;
	int				flag2;
	t_type			type;
	char			*value;
	struct s_token	*next;
	struct s_token	*prev;
}	t_token;

typedef struct s_input
{
	int				count;
	t_env			*env;
	char			**cmd;
	int				infile;
	int				outfile;
	struct s_input	*next;
}	t_input;

typedef struct s_cmd
{
	char			*pathname;
	char			**cmd;
	int				infile;
	int				outfile;
	struct s_cmd	*next;
}	t_cmd;

typedef struct s_shell
{
	int				last_pid;
	t_cmd			*cmds;
	t_env			*env;
}	t_shell;

int		handle_qoutes(t_token **data, char *str, int start, int *index);
int		extaract_command(t_cmd **cmd, t_token *data, t_input *input);
char	*process_expansion(char *str, int *i, t_env *env, int start);
void	open_files(t_token **token, t_input *input, t_token **data);
int		exec_child_builtin(t_cmd *cmd, t_shell **shell, int print);
char	*ft_substr(char const *s, unsigned int start, size_t len);
void	ft_append_env(t_env **envhead, char *key, char *value);
size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize);
void	create_execute_struct(t_token **data, t_shell **shell);
void	ft_update_env(t_env **envhead, char *key, char *value);
char	*join_command(char *str, char *s, int end, int start);
int		count_dolar(char *str, int *i, int *start, int *flag);
void	handle_redirection(t_token **data, char *str, int *i);
char	*find_other_qoute(char *str, int *start, int *index);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
char	*handle_unquoted_var(char *str, int *i, t_env *env);
void	handle_index(int *index, char *expanded, int start);
int		run_builtin(t_cmd *cmd, t_shell **shell, int print);
int		calculate_lenght(char *str, int *index, int *flag);
void	export_to_env(char *str, t_env **head, int append);
int		exec_cmd(t_cmd *cmd, char **envp, t_shell **shell);
int		ft_exit(char **args, t_shell **shell, int print);
int		ft_heredoc(char *limiter, int flag, t_env *env);
void	expand_redirections(t_token *data, t_env *env);
char	*get_exit_status(char *str, int *i, int start);
char	*handle_dquotes(char *str, int *i, t_env *env);
char	*ft_strtrim(char const *s1, char const *set);
t_env	*get_env_to_save(t_env **envhead, char *key);
char	*expand_qouting_word(char *str, t_env *env);
void	err_generic(char *cmd, char *arg, char *msg);
char	*ft_strjoin(char const *s1, char const *s2);
t_env	*get_env(t_env *env, char *key, int create);
void	exec_with_bash(char *pathname, char **envp);
void	ft_lstadd_back(t_token **lst, t_token *new);
char	*prossesing(char *str, int *i, t_env *env);
void	check_pecial_chracter(char *str, int flag);
int		ft_strcmp(const char *s1, const char *s2);
void	init_t_shell(t_shell **shell, char **env);
t_env	*cd_special_paths(char *key, t_env *env);
char	*ft_strndup(char const *str, size_t len);
int		tokenazation(t_token **data, char *str);
int		return_qoute(char *str, int *i, char c);
t_token	*ft_lstnew(char *value, t_type t_type);
void	remove_qoutes_from_list(t_token	*data);
char	*get_pathname(char *cmd, char **paths);
void	err_no_file_dir(char *cmd, char *arg);
char	*expand_line(char **line, t_env *env);
int		skip_qoute(char *str, int *i, char c);
int		set_status(int exit_status, int flag);
void	ft_add_back(t_cmd **lst, t_cmd *new);
void	ft_skip(char *str, int *i, int flag);
int		ft_export(char **args, t_env **head);
void	parsing(char *line, t_shell **shell);
int		open_file(char *filename, int flag);
char	*expanding(char **line, t_env *env);
char	*expand_word(char *str, t_env *env);
t_cmd	*ft_new(t_input *input, int *count);
char	*ft_get_var(char *key, t_env *head);
char	*remove_qoutes(char *str, int flag);
int		count_word(char const *str, char c);
char	*count_and_join(char *str, int *i);
int		ft_unset(char **args, t_env **env);
char	*ft_strrchr(const char *s, int c);
char	**ft_split(char const *s, char c);
t_env	*new_env(char *key, char *value);
int		calculate_str_lenght(char *line);
char	*ft_strchr(const char *s, int c);
void	err_nocmd(char *cmd, char *arg);
void	err_prmsn(char *cmd, char *arg);
int		ft_is_special_character(char c);
int		ft_cd(char **args, t_env *env);
void	ft_putendl_fd(char *s, int fd);
int		check_ambiguous(t_token *data);
void	ft_putstr_fd(char *s, int fd);
void	ft_putchar_fd(char c, int fd);
void	ft_close_fds(t_cmd *cmdhead);
char	*shell_level(char *oldvalue);
void	count_herdocs(t_token *data);
char	*expand_delimeter(char *str);
void	handle_signal_heredoc(int s);
char	*ft_hpwd(char *str, int flg);
int		valid_variable_name(char c);
int		ft_check(char *str, char c);
void	free_evirement(t_env *data);
char	**get_paths(t_shell *shell);
void	free_shell(t_shell **shell);
void	free_tokens(t_token **data);
int		simple_check(t_token *data);
int		handle_signals(int status);
char	*ft_strdup(const char *s1);
void	free_node(t_token **token);
void	run_cmds(t_shell **shell);
int		check_type(t_token *data);
int		check_syntax(char **line);
t_token	*ft_lstlast(t_token *lst);
int		sort_export(t_env *head);
int		ft_is_whitespace(char c);
int		ft_is_builtin(char *cmd);
void	free_comand(t_cmd *data);
int		ft_atoi(const char *str);
size_t	ft_strlen(const char *s);
void	export_error(char *str);
void	free_cmds(t_cmd	**cmds);
void	handle_ctrl_c(int sign);
int		ft_check_key(char *str);
void	check_data(t_cmd *data);
int		ft_echo(char **params);
int		ft_is_n_arg(char *arg);
char	**get_envs(t_env *env);
t_env	*set_env(char **envp);
void	free_ar(char **ar);
int		get_key(char *str);
int		ft_env(t_env *env);
int		ft_isalpha(int c);
int		ft_isdigit(int c);
int		ft_isalnum(int c);
void	ft_close(int fd);
char	*ft_itoa(int n);
void	ft_signal(void);
void	ft_signal(void);
int		ft_pwd(void);

#endif
