/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 19:08:48 by seungsch          #+#    #+#             */
/*   Updated: 2025/03/22 14:18:08 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include "./libft/libft.h"
# include <errno.h>
# include <fcntl.h>
# include <stdio.h>
# include <string.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

typedef struct s_cmd
{
	char	**cmd;
	int		pipe_des[2];
	int		hd_pipe_des[2];
	int		heredoc;
	char	*limiter;
}			t_cmd;

pid_t	*main_process(int ac, char **av, t_cmd *cmd, char **env);

void	process(t_cmd *cmd, int idx, char **env, int size);
void	pipe_setting(t_cmd *cmd, int idx, char **av, int size);
void	limit_pipe_close(int fd_1, int fd_2);
void	pipe_close(t_cmd *cmd, int size);
int		ft_strcmp(char *s1, char *s2);

void	freesplit(char **temp);
void	free_limit_double(char *a, char *b);
void	cmd_free(t_cmd *cmd, int size);
void	exit_on_error(t_cmd *cmd, int size, char *prefix);

#endif