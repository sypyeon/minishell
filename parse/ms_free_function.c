/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_free_function.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 13:43:42 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/21 22:19:56 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void    ms_free_split(char **split)
{
    int i;

    i = 0;
    if (!split)
        return ;
    while (split[i])
    {
        free(split[i]);
        i++;
    }
    free(split);
}

void    ms_free_cmd(t_cmd *cmd)
{
    while (cmd)
    {
        ms_free_split(cmd->x_cmd);
        ms_free_split(cmd->args);
        ms_free_split(cmd->redir_info);
        if (cmd->limiter)
            free(cmd->limiter);
        cmd = cmd->next;
    }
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
	t_cmd	*cmd;
	t_cmd	*to_free;

	cmd = info->head;
	while (cmd)
	{
		to_free = cmd;
		cmd = cmd->next;
		ms_free_cmd(to_free);
		if ((to_free->limiter))
			free(to_free->limiter);
		free(to_free);
	}
	ms_free_split(info->args);
	ms_free_split(info->path);
	free(info);
}
