/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_pipe.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 13:34:20 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/13 21:58:15 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	pipe_close(t_cmd *cmd)
{
	while (cmd != NULL)
	{
		if (cmd->in_fd != 0)
			close(cmd->in_fd);
		if (cmd->out_fd != 0)
			close(cmd->out_fd);
		if (cmd->pipe_fd[0] != 0)
		{
			close(cmd->pipe_fd[0]);
			close(cmd->pipe_fd[1]);
		}
		cmd = cmd->next;
	}
}

static void	process(t_cmd *cmd, char **env)
{
	if (execve(cmd->x_cmd[0], cmd->x_cmd, env) == -1)
	{
		write(2, "Error\n", 7);
		exit(1);
	}
}

static void	pipe_process(t_ms_info *cmd_info, char **env)
{
	t_cmd	*cmd;

	cmd = cmd_info->head;
	while (cmd != NULL)
	{
		pipe(cmd->pipe_fd);
		cmd->pid = fork();
		if (cmd->pid == 0)
		{
			dup_setting(cmd);
			pipe_close(cmd_info->head);
			process(cmd, env);
		}
		else
		{
			if (cmd->prev != NULL)
			{
				close(cmd->prev->pipe_fd[0]);
				close(cmd->prev->pipe_fd[1]);
			}
		}
		cmd = cmd->next;
	}
	pipe_close(cmd);
}

void	main_pipe(t_ms_info *cmd_info, char **env)
{
	t_cmd	*cmd;

	pipe_process(cmd_info, env);
	cmd = cmd_info->head;
	while (cmd != NULL)
	{
		waitpid(cmd->pid, NULL, 0);
		cmd = cmd->next;
	}
}
