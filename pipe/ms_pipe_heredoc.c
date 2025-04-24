/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_pipe_heredoc.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/20 16:42:45 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/23 21:24:10 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_struct.h"
#include "ms_signal.h"

static void	ms_hd_pipe_close(t_cmd *cmd)
{
	if (cmd->hd_pipe_fd[0] != 0)
	{
		close (cmd->hd_pipe_fd[0]);
		close (cmd->hd_pipe_fd[1]);
	}
}

void	ms_heredoc_process(t_cmd *cmd)
{
	char	*heredoc_input;
	int		in_dup;

	in_dup = dup(STDIN_FILENO);
	heredoc_signal();
	ms_hd_pipe_close(cmd);
	pipe(cmd->hd_pipe_fd);
	while (1)
	{
		heredoc_input = readline("> ");
		if (heredoc_input == NULL || g_ms_signum == SIGINT)
		{
			ms_hd_pipe_close(cmd);
			cmd->here_doc = -1;
			break ;
		}
		if (ms_strcmp(heredoc_input, cmd->limiter) == 0)
		{
			close(cmd->hd_pipe_fd[1]);
			break ;
		}
		write(cmd->hd_pipe_fd[1], heredoc_input, ft_strlen(heredoc_input));
		write(cmd->hd_pipe_fd[1], "\n", 1);
		free(heredoc_input);
	}
	dup2(in_dup, STDIN_FILENO);
	close(in_dup);
	g_ms_signum = 0;
	signal_lock();
}
