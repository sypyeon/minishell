/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_cmd_info_init.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 13:41:19 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/10 20:16:48 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// void	ms_check_cmd(t_ms_info *info, t_cmd *cmd)
// {
// 	while (cmd)
// 	{
// 		ms_redirection_check(cmd);
// 		ms_heredoc_check(cmd);
// 		cmd = cmd->next;
// 	}
// }

static t_cmd	*new_cmd(char **input)
{
	t_cmd	*new;

	new = (t_cmd *)ft_calloc(sizeof(t_cmd), 1);
	if (!new)
		return (NULL);
	new->args = input;
	return (new);
}

static void	cmd_add_back(t_ms_info *list, t_cmd *new)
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

int	ms_is_in_redir(char *str, int index)
{
	if (str[index] == '<')
	{
		index++;
		if (str[index] != '<')
			return (INPUT);
		if (str[index] == '<')
		{
			index++;
			if (str[index] == '<')
				return (-1);
			else
				return (HEREDOC);
		}
	}
	return (0);
}

int	ms_is_out_redir(char *str, int index)
{
	if (str[index] == '>')
	{
		index++;
		if (str[index] != '>')
			return (OUTPUT);
		if (str[index] == '>')
		{
			index++;
			if (str[index] == '>')
				return (-1);
			else
				return (APPEND);
		}
	}
	return (0);
}

int	ms_is_redir(char *str, int index, t_cmd *cmd)
{
	int	redir;

	redir = ms_is_in_redir(str, index);
	if (redir != 0)
	{
		cmd->redir_idx = index;
		return (redir);
	}
	redir = ms_is_out_redir(str, index);
	if (redir != 0)
	{
		cmd->redir_idx = index;
		return (redir);
	}
	return (0);
}

int	ms_valid_redir(char *str, t_cmd *cmd)
{
	int	i;
	int	redir;
	int	save_redir;
	int	redir_count;
	
	if (!str)
		return (-1);
	i = 0;
	redir_count = 0;
	save_redir = 0;
	while (str[i])
	{
		if (ms_is_quote(str[i]))
			i = ms_next_quote(str, i);
		redir = ms_is_redir(str, i, cmd);
		if (redir != 0 && redir_count == 0)
		{
			redir_count++;
			save_redir = redir;
		}
		else if (redir != 0 && redir_count != 0)
			return (-1);
		i++;
	}
	return (save_redir);
}

int	ms_find_redir_file(char *str, int idx)
{
	if (!str)
		return (0);
	idx++;
	while (str[idx])
	{
		if (ms_is_blank(str[idx]))
			return (idx);
		else
			idx++;
	}
	return (0);
}

char	*ms_redir_check(char *arg, t_cmd *cmd)
{
	char	*new_arg;
	int		trim_end;

	cmd->redir = ms_valid_redir(arg, cmd);
	if (cmd->redir > 0)
	{
		trim_end = ms_find_redir_file(arg, cmd->redir_idx);
		new_arg = ms_strdup_range(arg, cmd->redir_idx, trim_end);
		free(arg);
		return (new_arg);
	}
	return (arg);
}

char	*ms_convert_tab_to_space(char *str)
{
	int i;

	i = 0;
	while (str[i])
	{
		if (ms_is_quote(str[i]))
			i = ms_next_quote(str, i);
		if (str[i] == '\0')
			return (str);
		if (str[i] == '\t')
			str[i] = ' ';
		i++;
	}
	printf("converting: %s\n", str);
	return (str);
}

void	ms_cmd_info_init(t_ms_info *info, char *input, char **envp)
{
	int		i;
	t_cmd	*cmd;

	input = ms_convert_tab_to_space(input);
	info->path = find_path(envp);
	info->envp = envp;
	info->size = ms_check_pipe(input) + 1;
	info->args = ms_split(input, '|');
	if (!info->args)
		return (perror(""));
	i = 0;
	while (i < info->size)
	{
		printf("initial args: %s\n", info->args[i]);
		cmd = new_cmd(ms_split(info->args[i], ' '));
		info->args[i] = ms_redir_check(info->args[i], cmd);
		cmd->x_cmd = ms_split(info->args[i], ' ');
		cmd_add_back(info, cmd);
		i++;
	}
}
