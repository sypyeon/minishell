/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 22:01:57 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/13 21:51:16 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "./libft/libft.h"
# include "./builtin/ms_builtin.h"
# include "./hash/ms_hash.h"
# include <errno.h>
# include <fcntl.h>
# include <limits.h>
# include <stdbool.h>
# include <fcntl.h>
# include <unistd.h>
# include <stdio.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>

# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <signal.h>

# define	INPUT	1
# define	OUTPUT	2
# define	HEREDOC	3
# define	APPEND	4

typedef struct s_cmd
{
	char			**x_cmd;
	char			**args;
	char			**redir_info;
	pid_t			pid;
	int				redir;
	int				fd[2];
	int				hd_pipe_fd[2];
	int				in_fd;
	int				out_fd;
	int				here_doc;
	int				append;
	char			*limiter;
	struct s_cmd	*next;
	struct s_cmd	*prev;
}				t_cmd;

typedef struct s_ms_info
{
	int		size;
	char	**args;
	char	**envp;
	char	**path;
	t_cmd	*head;
	t_cmd	*tail;
}				t_ms_info;

int		ms_strcmp(char *str, char *cmp);
void	main_pipe(t_ms_info *cmd_info, char **env);
void	dup_setting(t_cmd *cmd);

void	access_check(t_cmd *cmd, char **path);
void	ms_execute_cmd(char **args, char **envp);
void	ms_child_execve(t_cmd *cmd, t_ms_info *info);
void	ms_cmd_child(t_cmd *cmd, t_ms_info *info, pid_t *pid);
void	ms_wait_child(t_ms_info *info, pid_t *pid);
void	ms_run_input(t_ms_info *info);

int		ms_check_pipe(char *input);
// void	ms_check_cmd(t_ms_info *info, t_cmd *cmd);
void	ms_cmd_info_init(t_ms_info *info, char *input, char **envp);

char	**find_path(char **envp);

void	ms_free_node(t_cmd *cmd);
void	ms_free_info(t_ms_info *info);
void	ms_close_fd(t_cmd *node);

int		ms_strcmp(char *str, char *cmp);
int		ms_is_quote(char c);
int		ms_next_quote(char *line, int i);
int		ms_check_pipe(char *input);

int		ms_is_blank(char c);

char	*ms_strdup_range(char *str, int start, int end);
char	**ms_split(char *to_split, char delimiter);

char	*set_env_val_if_dollar_sign(char *str);

void	ms_print_info(t_ms_info *info);

#endif
