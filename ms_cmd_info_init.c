/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_cmd_info_init.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 13:41:19 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/06 18:38:19 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ms_check_cmd(t_cmd_info *info, t_cmd *cmd)
{
	while (cmd)
	{
		ms_redirection_check(cmd);
		ms_heredoc_check(cmd);
		cmd = cmd->next;
	}
}

static t_cmd	*new_cmd(char **input)
{
	t_cmd	*new;

	new = (t_cmd *)ft_calloc(sizeof(t_cmd), 1);
	if (!new)
		return (NULL);
	new->args = input;
	return (new);
}

static void	cmd_add_back(t_cmd_info *list, t_cmd *new)
{
	if (!list->head)
		list->head = new;
	else
	{
		list->tail->next = new;
		new->prev = list->tail;
	}
	list->tail = new;
}

void	ms_cmd_info_init(t_cmd_info *info, char *input, char **envp)
{
	int		i;
	t_cmd	*cmd;
	char	*to_split;

	info->path = find_path(envp);
	info->envp = envp;
	info->size = ms_check_pipe(input) + 1;
	info->args = ms_split(input, '|');
	if (!info->args)
		return (perror(""));
	i = 0;
	while (i < info->size)
	{
		cmd = new_cmd(ms_split_args(info->args[i]));
		cmd_add_back(info, cmd);
		i++;
	}
}
