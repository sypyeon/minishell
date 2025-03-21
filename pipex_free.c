/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_free_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/13 18:52:51 by seungsch          #+#    #+#             */
/*   Updated: 2025/03/05 20:07:47 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	freesplit(char **temp)
{
	int	i;

	if (temp == NULL)
		return ;
	i = -1;
	while (temp[++i])
		free(temp[i]);
	free(temp);
}

void	cmd_free(t_cmd *cmd, int size)
{
	while (size--)
	{
		freesplit(cmd[size].cmd);
	}
	free(cmd->limiter);
	free(cmd);
}

void	free_limit_double(char *a, char *b)
{
	free(a);
	free(b);
}

void	exit_on_error(t_cmd *cmd, int size, char *postfix)
{
	ft_putstr_fd("pipex: ", 2);
	ft_putstr_fd(strerror(errno), 2);
	ft_putstr_fd(": ", 2);
	ft_putstr_fd(postfix, 2);
	ft_putstr_fd("\n", 2);
	cmd_free(cmd, size);
	exit(errno);
}
