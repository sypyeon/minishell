/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_pipe.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 13:34:20 by seungsch          #+#    #+#             */
<<<<<<< Updated upstream
/*   Updated: 2025/04/23 18:24:12 by sipyeon          ###   ########.fr       */
=======
/*   Updated: 2025/04/23 17:47:49 by seungsch         ###   ########.fr       */
>>>>>>> Stashed changes
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "ms_parse.h"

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
	char	**argv;
	char	**envp;

	argv = ms_split_dup(cmd->x_cmd);
	envp = change_hash(*hash);
	ms_free_info(info);
	free_hash(hash);
	(void)flag;
	if (execve(argv[0], argv, envp) == -1)
	{
		ms_free_split(argv);
		ms_free_split(envp);
		perror("execve :");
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
			{
				access_check(cmd, info->path);
				process(cmd, hash, builtin_flag, info);
			}
			ms_free_info(info);
			free_hash(hash);
			exit(1);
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
