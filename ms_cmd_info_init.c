/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_cmd_info_init.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 13:41:19 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/09 17:36:02 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ms_check_cmd(t_ms_info *info, t_cmd *cmd)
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

int	ms_is_out_redir(char *str, int index)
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

int	ms_is_in_redir(char *str, int index)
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

int	ms_is_redir(char *str, int index)
{
	int	redir;

	redir = ms_is_in_redir;
	if (redir != 0)
		return (redir);
	redir = ms_is_out_redir;
	if (redir != 0)
		return (redir);
	return (0);
}

int	ms_valid_redir(char *str)
{
	int	i;
	int	redir;
	int	save_redir;
	int	redir_count;
	
	i = 0;
	redir_count = 0;
	while (str[i])
	{
		if (ms_is_quote(str[i]))
			i = ms_next_quote(str, i);
		redir = ms_is_redir(str, i);
		if (redir != 0 && redir_count == 0)
		{
			redir_count++;
			save_redir = redir;
		}
		else if (redir != 0 && redir_count != 0)
			return (-1);
		i++;
	}
	return (redir);
}

int	ms_redir_trim(char *str)
{
	int	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
	{
		if (ms_is_redir(str[i]))
		{
			i++;
			if (str[i] == '<' || str[i] == '>')
			{
				
			}
			else
				return ();
		}
		else
			i++;
	}
	return (0);
}

char	*ms_redir_check(char *arg, t_cmd *cmd)
{
	cmd->redir = ms_valid_redir(arg);
	if (cmd->redir != 0)
	{
		if ()
	}
	return (arg);
}

void	ms_cmd_info_init(t_ms_info *info, char *input, char **envp)
{
	int		i;
	char	**x_cmd;
	char	*to_split;
	t_cmd	*cmd;

	info->path = find_path(envp);
	info->envp = envp;
	info->size = ms_check_pipe(input) + 1;
	info->args = ms_split(input, '|');
	if (!info->args)
		return (perror(""));
	i = 0;
	while (i < info->size)
	{
		cmd = new_cmd(NULL);
		info->args[i] = ms_redir_check(info->args[i], cmd);
		x_cmd = ms_split_args(info->args[i]);
		cmd_add_back(info, cmd);
		i++;
	}
}
