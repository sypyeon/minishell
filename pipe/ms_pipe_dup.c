/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_pipe_dup.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 18:23:22 by seungsch          #+#    #+#             */
<<<<<<< Updated upstream
/*   Updated: 2025/04/23 18:23:36 by sipyeon          ###   ########.fr       */
=======
/*   Updated: 2025/04/23 17:42:23 by seungsch         ###   ########.fr       */
>>>>>>> Stashed changes
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "ms_parse.h"

static void	dup_process(int in_fd, int out_fd, char *postfix)
{
	int	dup_check;
	
	dup_check = dup2(in_fd, out_fd);
	if (dup_check == -1)
	{
		ft_putstr_fd("minishell: ", 2);
		ft_putstr_fd(postfix, 2);
		ft_putstr_fd(": ",2);
		ft_putendl_fd(strerror(errno), 2);
		exit(1);
	}
	free(postfix);
}

static void	first_node_setting(t_cmd *cmd)
{
	int	redir;
	int	i;

	i = 0;
	while (cmd->redir_info[i])
	{
		redir = ms_is_redir(cmd->redir_info[i], 0);
		if (redir == INPUT)
			break ;
		i++;
	}
	if (cmd->here_doc == 1)
		dup2(cmd->hd_pipe_fd[0], STDIN_FILENO);
	else if (cmd->in_fd != 0)
		dup_process(cmd->in_fd, STDIN_FILENO, \
		ft_strtrim(cmd->redir_info[i], " <>"));
	if (cmd->out_fd != 0)
		dup2(cmd->out_fd, STDOUT_FILENO);
	else if (cmd->next != NULL)
		dup2(cmd->pipe_fd[1], STDOUT_FILENO);
}

static void	last_node_setting(t_cmd *cmd)
{
	int	redir;
	int	i;

	i = 0;
	while (cmd->redir_info[i])
	{
		redir = ms_is_redir(cmd->redir_info[i], 0);
		if (redir == INPUT)
			break ;
		i++;
	}
	if (cmd->in_fd != 0)
		dup_process(cmd->in_fd, STDIN_FILENO, \
		ft_strtrim(cmd->redir_info[0], " <>"));
	else if (cmd->here_doc == 1)
		dup2(cmd->hd_pipe_fd[0], STDIN_FILENO);
	else
		dup2(cmd->prev->pipe_fd[0], STDIN_FILENO);
	if (cmd->out_fd)
		dup2(cmd->out_fd, STDOUT_FILENO);
}

static void	middle_node_setting(t_cmd *cmd)
{
	int	redir;
	int	i;

	i = 0;
	while (cmd->redir_info[i])
	{
		redir = ms_is_redir(cmd->redir_info[i], 0);
		if (redir == INPUT)
			break ;
		i++;
	}
	if (cmd->here_doc == 1)
		dup2(cmd->hd_pipe_fd[0], STDIN_FILENO);
	else if (cmd->in_fd)
		dup_process(cmd->in_fd, STDIN_FILENO, \
		ft_strtrim(cmd->redir_info[0], " <>"));
	else
		dup2(cmd->prev->pipe_fd[0], STDIN_FILENO);
	if (cmd->out_fd)
		dup2(cmd->out_fd, STDOUT_FILENO);
	else
		dup2(cmd->pipe_fd[1], STDOUT_FILENO);
}

void	dup_setting(t_cmd *cmd)
{
	if (cmd->prev == NULL)
	{
		first_node_setting(cmd);
	}
	else if (cmd->next == NULL)
		last_node_setting(cmd);
	else
		middle_node_setting(cmd);
}
