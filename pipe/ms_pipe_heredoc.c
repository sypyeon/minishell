/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_pipe_heredoc.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/20 16:42:45 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/21 00:33:34 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ms_heredoc_process(t_cmd *cmd)
{
	char	*heredoc_input;

	heredoc_signal();
	if (cmd->hd_pipe_fd[0] != 0)
	{
		close (cmd->hd_pipe_fd[0]);
		close (cmd->hd_pipe_fd[1]);
	}
	pipe(cmd->hd_pipe_fd);
	while (1)
	{
		heredoc_input = readline("> ");
		if (ms_strcmp(heredoc_input, cmd->limiter) == 0)
			break ;
		write(cmd->hd_pipe_fd[1], heredoc_input, ft_strlen(heredoc_input));
		write(cmd->hd_pipe_fd[1], "\n", 1);
		free(heredoc_input);
	}
	signal_lock();
}
