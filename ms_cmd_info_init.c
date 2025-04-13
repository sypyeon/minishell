/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_cmd_info_init.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 13:41:19 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/13 21:11:40 by sipyeon          ###   ########.fr       */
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

int	ms_is_redir(char *str, int index)
{
	int	redir;

	redir = ms_is_in_redir(str, index);
	if (redir != 0)
		return (redir);
	redir = ms_is_out_redir(str, index);
	if (redir != 0)
		return (redir);
	return (0);
}

int	ms_valid_redir(char *str)
{
	int	i;
	int	redir;
	int	redir_count;
	
	if (!str)
		return (-1);
	i = 0;
	redir_count = 0;
	while (str[i])
	{
		if (ms_is_quote(str[i]))
			i = ms_next_quote(str, i);
		redir = ms_is_redir(str, i);
		if (redir != 0)
			redir_count++;
		i++;
	}
	return (redir_count);
}

int	ms_find_redir_arg(char *str, int i)
{
	if (!str)
		return (0);
	if (str[i] == '<' || str[i] == '>')
		i++;
	while (ms_is_blank(str[i]))
		i++;
	if (str[i] == '\0')
		return (0);
	if (str[i] == '<' || str[i] == '>')
		return (0);
	while (str[i])
	{
		if (ms_is_quote(str[i]))
			i = ms_next_quote(str, i);
		if (ms_is_blank(str[i]))
			break ;
		i++;
	}
	return (i);
}

char	*ms_remove_redir(char *arg, int trim_idx)
{
	int		i;
	char	*result;
	char	*front;
	char	*back;

	i = 0;
	while (arg[i] && arg[i] != '<' && arg[i] != '>')
		i++;
	front = ms_strdup_range(arg, 0, i);
	back = ms_strdup_range(arg, trim_idx, ft_strlen(arg));
	result = ft_strjoin(front, back);
	free(front);
	free(back);
	free(arg);
	return (result);
}

int	ms_find_redir_idx(char *arg)
{
	int	i;

	i = 0;
	while (arg[i])
	{
		if (arg[i] == '<' || arg[i] == '>')
			break ;
		i++;
	}
	return (i);
}

char	*ms_redir_check(char *arg, t_cmd *cmd)
{
	int		i;
	int		redir_idx;
	int		trim_end;
	char	*new_arg;

	cmd->redir = ms_valid_redir(arg);
	cmd->redir_info = (char **)ft_calloc(cmd->redir + 1, sizeof(char *));
	if (cmd->redir > 0)
	{
		new_arg = arg;
		i = 0;
		while (i < cmd->redir)
		{
			redir_idx = ms_find_redir_idx(new_arg);
			trim_end = ms_find_redir_arg(new_arg, redir_idx + 1);
			cmd->redir_info[i] = ms_strdup_range(new_arg, redir_idx, trim_end);
			new_arg = ms_remove_redir(new_arg, trim_end);
			ft_printf("%s\n", cmd->redir_info[i]);
			i++;
		}
		cmd->redir_info[i] = NULL;
		ft_printf("%s\n", new_arg);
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
	return (str);
}

void	ms_cmd_info_init(t_ms_info *info, char *input, char **envp)
{
	int		i;
	t_cmd	*cmd;

	input = ms_convert_tab_to_space(input);
	input = set_env_val_if_dollar_sign(input);
	info->path = find_path(envp);
	info->envp = envp;
	info->size = ms_check_pipe(input) + 1;
	info->args = ms_split(input, '|');
	if (!info->args)
		return (perror(""));
	i = 0;
	while (i < info->size)
	{
		info->args[i] = ft_strtrim(info->args[i], " \t");
		cmd = new_cmd(ms_split(info->args[i], ' '));
		info->args[i] = ms_redir_check(info->args[i], cmd);
		cmd->x_cmd = ms_split(info->args[i], ' ');
		cmd_add_back(info, cmd);
		i++;
	}
}
