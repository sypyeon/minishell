/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_free_func.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 13:43:42 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/13 22:01:44 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ms_free_node(t_cmd *cmd)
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

void	ms_free_info(t_ms_info *info)
{
	int		i;
	t_cmd	*node;
	t_cmd	*to_free;

	node = info->head;
	while (node)
	{
		to_free = node;
		ms_free_node(to_free);
		node = node->next;
		free(to_free);
		if ((node->limiter))
			free(node->limiter);
	}
	i = 0;
	while (info->path[i])
	{
		free(info->path[i]);
		i++;
	}
	free(info->path);
}

void	ms_close_fd(t_cmd *node)
{
	if (node->pipe_fd[0])
		close(node->pipe_fd[0]);
	if (node->pipe_fd[1])
		close(node->pipe_fd[1]);
	if (node->in_fd)
		close(node->in_fd);
	if (node->out_fd)
		close(node->out_fd);
}
