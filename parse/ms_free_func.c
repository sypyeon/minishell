/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_free_func.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 13:43:42 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/21 19:22:43 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ms_free_cmd(t_cmd *cmd)
{
	int	i;

	i = 0;
	if (!cmd->args)
		return ;
	while (cmd->args[i])
	{
		free(cmd->args[i]);
		i++;
	}
	free(cmd->args);
}

void	ms_close_fd(t_cmd *cmd)
{
	if (cmd->pipe_fd[0] <= 0)
		close(cmd->pipe_fd[0]);
	if (cmd->pipe_fd[1] <= 0)
		close(cmd->pipe_fd[1]);
	if (cmd->in_fd <= 0)
		close(cmd->in_fd);
	if (cmd->out_fd <= 0)
		close(cmd->out_fd);
}

void	ms_free_info(t_ms_info *info)
{
	int		i;
	t_cmd	*cmd;
	t_cmd	*to_free;

	cmd = info->head;
	while (cmd)
	{
		to_free = cmd;
		cmd = cmd->next;
		ms_free_cmd(to_free);
		free(to_free);
		if ((cmd->limiter))
			free(cmd->limiter);
	}
	i = 0;
	while (info->path[i])
	{
		free(info->path[i]);
		i++;
	}
	free(info->path);
}
