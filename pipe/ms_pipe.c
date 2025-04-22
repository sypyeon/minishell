/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_pipe.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 13:34:20 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/22 22:47:45 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void parent_process(t_cmd *cmd)
{
	if (cmd->prev != NULL)
	{
		close(cmd->prev->pipe_fd[0]);
		close(cmd->prev->pipe_fd[1]);
	}
	if (cmd->hd_pipe_fd[0] != 0)
	{
		close(cmd->hd_pipe_fd[0]);
		close(cmd->hd_pipe_fd[1]);
	}
}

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
		if (cmd->hd_pipe_fd[0] != 0)
		{
			close(cmd->hd_pipe_fd[0]);
			close(cmd->hd_pipe_fd[1]);
		}
		cmd = cmd->next;
	}
}

static void	process(t_cmd *cmd, t_hash *hash, int flag, t_ms_info *info)
{
	if (flag == 1)
	{
		free_hash(hash);
		exit(1);
	}
	if (execve(cmd->x_cmd[0], cmd->x_cmd, change_hash(*hash)) == -1)
	{
		perror("execve :");
		ms_free_info(info);
		free_hash(hash);
		exit(1);
	}
}

static void	pipe_process(t_ms_info *info, t_hash *hash)
{
	t_cmd	*cmd;
	int		builtin_flag;

	builtin_flag = 0;
	cmd = info->head;
	while (cmd != NULL)
	{
		pipe(cmd->pipe_fd);
		cmd->pid = fork();
		if (cmd->pid == 0)
		{
			signal_unlock();
			dup_setting(cmd);
			pipe_close(info->head);
			builtin_flag = builtin_check(cmd, hash, 0, info);
			if (builtin_flag == 0)
				access_check(cmd, info->path);
			process(cmd, hash, builtin_flag, info);
		}
		else
			parent_process(cmd);
		cmd = cmd->next;
	}
	pipe_close(cmd);
}

void	main_pipe(t_ms_info *info, t_hash *hash)
{
	t_cmd	*cmd;
	int		status;

	status = 0;
	pipe_process(info, hash);
	cmd = info->head;
	while (cmd != NULL)
	{
		waitpid(cmd->pid, &status, 0);
		cmd = cmd->next;
	}
	exit_code_setting(hash, status);
}
