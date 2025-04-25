/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_pipe_heredoc.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/20 16:42:45 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/25 17:31:30 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_pipe.h"

static void	ms_hd_pipe_close(t_cmd *cmd)
{
	if (cmd->hd_pipe_fd[0] != 0)
	{
		close (cmd->hd_pipe_fd[0]);
		close (cmd->hd_pipe_fd[1]);
	}
}

static void	hd_pipe_close(char	*heredoc_input, t_cmd *cmd)
{
	if (heredoc_input == NULL || g_ms_signum == SIGINT)
	{
		ms_hd_pipe_close(cmd);
		cmd->here_doc = -1;
	}
	if (ms_strcmp(heredoc_input, cmd->limiter) == 0)
		close(cmd->hd_pipe_fd[1]);
}

void	ms_heredoc_process(t_cmd *cmd, t_hash *hash)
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
		if (ms_strcmp(heredoc_input, cmd->limiter) == 0 || \
			(heredoc_input == NULL || g_ms_signum == SIGINT))
		{
			hd_pipe_close(heredoc_input, cmd);
			break ;
		}
		write(cmd->hd_pipe_fd[1], heredoc_input, ft_strlen(heredoc_input));
		write(cmd->hd_pipe_fd[1], "\n", 1);
		free(heredoc_input);
	}
	dup2(in_dup, STDIN_FILENO);
	close(in_dup);
	set_path(hash, "?", ft_itoa(128 + g_ms_signum));
	g_ms_signum = 0;
	signal_lock();
}
