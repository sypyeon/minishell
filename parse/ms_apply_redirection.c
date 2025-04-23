/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_apply_redirection.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/28 16:55:21 by seungsch          #+#    #+#             */
<<<<<<< Updated upstream
/*   Updated: 2025/04/23 18:22:19 by sipyeon          ###   ########.fr       */
=======
/*   Updated: 2025/04/23 17:42:23 by seungsch         ###   ########.fr       */
>>>>>>> Stashed changes
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "ms_parse.h"

void	ms_apply_redirection(t_cmd *cmd)
{
	int		i;
	int		redir;
	char	*file_name;

	i = 0;
	if (!cmd->redir_info)
		return ;
	while (cmd->redir_info[i])
	{
		redir = ms_is_redir(cmd->redir_info[i], 0);
		file_name = ft_strtrim(cmd->redir_info[i], " <>");
		if (redir == INPUT)
			cmd->in_fd = open(file_name, O_RDONLY);
		else if (redir == HEREDOC)
		{
			cmd->here_doc = 1;
			cmd->limiter = file_name;
			ms_heredoc_process(cmd);
		}
		else if (redir == OUTPUT)
			cmd->out_fd = open(file_name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		else if (redir == APPEND)
			cmd->out_fd = open(file_name, O_WRONLY | O_CREAT | O_APPEND, 0644);
		free(file_name);
		i++;
	}
}
