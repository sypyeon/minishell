/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_run_input.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 13:00:19 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/14 15:50:13 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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

void	ms_run_input(t_ms_info *info, char **env)
{
	access_check(info->head, info->path);
	main_pipe(info, env);
}
