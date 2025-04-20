/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_pipe.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 13:34:20 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/20 22:57:13 by seungsch         ###   ########.fr       */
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

static void	process(t_cmd *cmd, t_hash *hash, int flag)
{
	if (flag == 1)
	{
		free_hash(hash);
		exit(1);
	}
	if (execve(cmd->x_cmd[0], cmd->x_cmd, change_hash(*hash)) == -1)
	{
		write(2, "Error\n", 7);
		free_hash(hash);
		exit(1);
	}
}

static void	pipe_process(t_ms_info *cmd_info, t_hash *hash)
{
	t_cmd	*cmd;
	int		builtin_flag;

	builtin_flag = 0;
	cmd = cmd_info->head;
	while (cmd != NULL)
	{
		pipe(cmd->pipe_fd);
		cmd->pid = fork();
		if (cmd->pid == 0)
		{
			signal_unlock();
			dup_setting(cmd);
			pipe_close(cmd_info->head);
			builtin_flag = builtin_check(cmd, hash, 0);
			if (builtin_flag == 0)
				access_check(cmd, cmd_info->path);
			process(cmd, hash, builtin_flag);
		}
		else
			parent_process(cmd);
		cmd = cmd->next;
	}
	pipe_close(cmd);
}

void	main_pipe(t_ms_info *cmd_info, t_hash *hash)
{
	t_cmd	*cmd;
	int		status;

	status = 0;
	pipe_process(cmd_info, hash);
	cmd = cmd_info->head;
	while (cmd != NULL)
	{
		waitpid(cmd->pid, &status, 0);
		cmd = cmd->next;
	}
	exit_code_setting(hash, status);
}
