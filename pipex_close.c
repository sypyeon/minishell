/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_close.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/17 21:29:01 by seungsch          #+#    #+#             */
/*   Updated: 2025/03/21 21:58:14 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	limit_pipe_close(int fd_1, int fd_2)
{
	close(fd_1);
	close(fd_2);
}

void	pipe_close(t_cmd *cmd, int size)
{
	int	i;

	if (cmd->heredoc == 1)
	{
		close(cmd->hd_pipe_des[0]);
		close(cmd->hd_pipe_des[1]);
		cmd->heredoc = 0;
	}
	i = -1;
	while (++i < size)
	{
		if (cmd[i].pipe_des[0] != 0)
		{
			close(cmd[i].pipe_des[0]);
			cmd[i].pipe_des[0] = 0;
		}
		if (cmd[i].pipe_des[1] != 0)
		{
			close(cmd[i].pipe_des[1]);
			cmd[i].pipe_des[1] = 0;
		}
	}
}
