/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/28 16:55:21 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/14 15:51:35 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	init_params(t_cmd *cmd, char **args)
{
	int			i;

	i = 1;
	while (args[i])
	{
		if (ms_strcmp(args[i], "<") == 0)
			cmd->in_fd = open(args[i + 1], O_RDONLY);
		else if (ms_strcmp(args[i], "<<") == 0)
		{
			cmd->here_doc = 1;
			cmd->limiter = args[i + 1];
		}
		if (ms_strcmp(args[i], ">") == 0)
			cmd->out_fd = open(args[i + 1], O_WRONLY | O_CREAT | O_TRUNC);
		else if (ms_strcmp(args[i], ">>") == 0)
			cmd->out_fd = open(args[i + 1], O_WRONLY | O_CREAT | O_APPEND);
		i++;
	}
}
