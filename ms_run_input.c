/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_run_input.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 13:00:19 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/11 14:56:07 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	access_check(t_cmd *cmd, char **path)
{
	int		path_idx;
	char	*command;
	char	*temp;

	path_idx = 0;
	while (path[path_idx])
	{
		temp = ft_strjoin("/", cmd->x_cmd[0]);
		command = ft_strjoin(path[path_idx], temp);
		free(temp);
		if (access(command, X_OK) == 0)
			cmd->x_cmd[0] = command;
		else
		free(command);
		path_idx++;
	}
	printf("path = %s\n", cmd->x_cmd[0]);
}

void	ms_execute_cmd(char **args, char **envp)
{
	pid_t	pid;

	pid	= fork();
	if (pid == 0)
	{
		if (execve(args[0], args, envp) == -1)
		{
			perror(args[0]);
			exit(errno);
		}
	}
	else
		waitpid(pid, NULL, 0);
}

void	ms_child_execve(t_cmd *cmd, t_ms_info *info)
{
	if (cmd->prev)
	{
		dup2(cmd->prev->fd[0], STDIN_FILENO);
		close(cmd->prev->fd[0]);
		close(cmd->prev->fd[1]);
	}
	else
		dup2(cmd->in_fd, STDIN_FILENO);
	close(cmd->in_fd);
	if (cmd->next)
	{
		dup2(cmd->fd[1], STDOUT_FILENO);
		close(cmd->fd[0]);
		close(cmd->fd[1]);
	}
	else
		dup2(cmd->out_fd, STDOUT_FILENO);
	close(cmd->out_fd);
	if (execve(cmd->x_cmd[0], cmd->x_cmd, info->envp) == -1)
	{
		perror(cmd->x_cmd[0]);
		ms_free_info(info);
		exit(errno);
	}
}

void	ms_cmd_child(t_cmd *cmd, t_ms_info *info, pid_t *pid)
{
	int	i;

	i = 0;
	while (cmd)
	{
		if (cmd->next)
			pipe(cmd->fd);
		pid[i] = fork();
		if (pid[i] == 0)
		{
			free(pid);
			ms_child_execve(cmd, info);
		}
		if (cmd->prev)
		{
			close(cmd->prev->fd[0]);
			close(cmd->prev->fd[1]);
		}
		cmd = cmd->next;
		i++;
	}
}

void	ms_wait_child(t_ms_info *info, pid_t *pid)
{
	int	i;

	i = 0;
	while (i < info->size)
	{
		waitpid(pid[i], NULL, 0);
		i++;
	}
}

void	ms_run_input(t_ms_info *info)
{
	pid_t	*pid;

	pid = (pid_t *)ft_calloc(sizeof(pid_t), info->size);
	// ms_check_cmd(info->head);
	access_check(info->head, info->path);
	ms_cmd_child(info->head, info, pid);
	ms_wait_child(info, pid);
}
