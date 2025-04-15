/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_run_input.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 13:00:19 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/15 15:34:44 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int		builtin_check(t_ms_info	*info, t_hash *hash)
{
	if (ms_strcmp(info->head->x_cmd[0], "cd") == 0)
		ms_builtin_cd(hash, info->head->x_cmd[1]);
	else if (ms_strcmp(info->head->x_cmd[0], "env") == 0)
		ms_builtin_env(hash);
	else if (ms_strcmp(info->head->x_cmd[0], "pwd") == 0)
		ms_builtin_pwd(hash);
	else if (ms_strcmp(info->head->x_cmd[0], "export") == 0)
		ms_builtin_export(hash, info->head->x_cmd);
	else if (ms_strcmp(info->head->x_cmd[0], "unset") == 0)
		ms_builtin_unset(hash, info->head->x_cmd);
	else if (ms_strcmp(info->head->x_cmd[0], "echo") == 0)
		ms_builtin_echo(hash, info->head->x_cmd[1]);
	else if (ms_strcmp(info->head->x_cmd[0], "exit") == 0)
		ms_builtin_exit(hash);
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

	builtin_flag = builtin_check(info, hash);
	access_check(info->head, info->path);
	if (builtin_flag == 0)
		main_pipe(info, hash);
}
