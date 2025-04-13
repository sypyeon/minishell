/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 22:01:57 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/13 15:49:20 by seungsch         ###   ########.fr       */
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
# include <unistd.h>

typedef struct s_cmd
{
	int				in_fd;
	int				out_fd;
	int				here_doc;
	char			*limiter;
	char			**cmd;
	pid_t			pid;
	int				hd_pipe_fd[2];
	int				pipe_fd[2];
	struct s_cmd	*next;
	struct s_cmd	*prev;
}					t_cmd;

typedef struct s_cmd_info
{
	int				size;
	char			**path;
	t_cmd			*head;
	t_cmd			*tail;
}					t_cmd_info;

t_cmd	*new_cmd(char **cmd);
void	cmd_add_back(t_cmd_info *list, t_cmd *new);
void	save_cmd(t_cmd_info *list, char **args);
int		ms_strcmp(char *str, char *cmp);
void	main_pipe(t_cmd_info *cmd_info, char **env);
void	dup_setting(t_cmd *cmd);

#endif
