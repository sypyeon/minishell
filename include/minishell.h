/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 22:01:57 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/20 18:16:41 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft.h"
# include "ms_env.h"
# include "ms_builtin.h"
# include "ms_hash.h"
# include "ms_struct.h"
# include "ms_signal.h"
# include <errno.h>
# include <fcntl.h>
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

# define INPUT		1
# define OUTPUT		2
# define HEREDOC	3
# define APPEND		4

int		ms_strcmp(char *str, char *cmp);
void	main_pipe(t_ms_info *cmd_info, t_hash *hash);
void	dup_setting(t_cmd *cmd);
void	ms_run_input(t_ms_info *info, t_hash *hash);
int		builtin_check(t_cmd	*cmd, t_hash *hash, int flag);
void	access_check(t_cmd *cmd, char **path);
void	exit_code_setting(t_hash *hash, int status);
void	ms_heredoc_process(t_cmd *cmd);

int		ms_check_pipe(char *input);
void	ms_cmd_info_init(t_ms_info *info, char *input, t_hash *hash);

void	ms_free_node(t_cmd *cmd);
void	ms_free_info(t_ms_info *info);
void	ms_close_fd(t_cmd *node);

#endif
