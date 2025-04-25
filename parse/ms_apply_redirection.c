/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_apply_redirection.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/28 16:55:21 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/25 17:18:32 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_parse.h"
#include "libft.h"

void	ms_heredoc_process(t_cmd *cmd, t_hash *hash);

static void	ms_identify_redirection(t_cmd *cmd, t_hash *hash, int i)
{
	int		redir;
	char	*file_name;

	redir = ms_is_redir(cmd->redir_info[i], 0);
	file_name = ft_strtrim(cmd->redir_info[i], " <>");
	if (redir == INPUT)
		cmd->in_fd = open(file_name, O_RDONLY);
	else if (redir == HEREDOC)
	{
		cmd->here_doc = 1;
		cmd->limiter = file_name;
		ms_heredoc_process(cmd, hash);
	}
	else if (redir == OUTPUT)
		cmd->out_fd = open(file_name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	else if (redir == APPEND)
		cmd->out_fd = open(file_name, O_WRONLY | O_CREAT | O_APPEND, 0644);
	free(file_name);
}

void	ms_apply_redirection(t_cmd *cmd, t_hash *hash)
{
	int		i;

	i = 0;
	if (!cmd->redir_info)
		return ;
	while (cmd->redir_info[i])
	{
		ms_identify_redirection(cmd, hash, i);
		i++;
	}
}
