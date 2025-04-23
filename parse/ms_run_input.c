/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_run_input.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 13:00:19 by sipyeon           #+#    #+#             */
<<<<<<< Updated upstream
/*   Updated: 2025/04/23 18:23:13 by sipyeon          ###   ########.fr       */
=======
/*   Updated: 2025/04/23 17:55:12 by seungsch         ###   ########.fr       */
>>>>>>> Stashed changes
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_check(t_cmd	*cmd, t_hash *hash, int flag, t_ms_info *info)
{
	if (flag == 1)
		return (0);
	if (ms_strcmp(cmd->x_cmd[0], "cd") == 0)
		ms_builtin_cd(hash, cmd->x_cmd[1]);
	else if (ms_strcmp(cmd->x_cmd[0], "env") == 0)
		ms_builtin_env(hash);
	else if (ms_strcmp(cmd->x_cmd[0], "pwd") == 0)
		ms_builtin_pwd(hash);
	else if (ms_strcmp(cmd->x_cmd[0], "export") == 0)
		ms_builtin_export(hash, cmd->x_cmd);
	else if (ms_strcmp(cmd->x_cmd[0], "unset") == 0)
		ms_builtin_unset(hash, cmd->x_cmd);
	else if (ms_strcmp(cmd->x_cmd[0], "echo") == 0)
		ms_builtin_echo(hash, cmd->x_cmd);
	else if (ms_strcmp(cmd->x_cmd[0], "exit") == 0)
<<<<<<< Updated upstream
		ms_builtin_exit(hash, info);
=======
		ms_builtin_exit(hash, cmd->x_cmd);
>>>>>>> Stashed changes
	else
		return (0);
	return (1);
}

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
}

void	ms_run_input(t_ms_info *info, t_hash *hash)
{
	int	builtin_flag;
	t_cmd *cmd;

	cmd = info->head;
	while (cmd != NULL)
	{
		if (cmd->x_cmd[0] == NULL)
		{
			ft_printf("SyntaxError : invalid syntax\n");
			return ;
		}
		if (cmd->here_doc == -1)
			return ;
		cmd = cmd->next;
	}
	t_cmd *cmd;

	cmd = info->head;
	while (cmd != NULL)
	{
		if (cmd->x_cmd[0] == NULL)
		{
			ft_printf("SyntaxError : invalid syntax\n");
			return ;
		}
		if (cmd->here_doc == -1)
			return ;
		cmd = cmd->next;
	}
	if (info->head->next != NULL)
		builtin_flag = builtin_check(info->head, hash, 1, info);
	else
		builtin_flag = builtin_check(info->head, hash, 0, info);
	if (builtin_flag == 0)
		main_pipe(info, hash);
}
