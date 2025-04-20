/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_pipe_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/18 21:37:19 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/20 22:37:03 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	exit_code_setting(t_hash *hash, int status)
{
	if (WIFEXITED(status))
		set_path(hash, MS_EXIT_CODE, ft_itoa(WEXITSTATUS(status)));
	else if (WIFSIGNALED(status))
	{
		write(STDOUT_FILENO, "\n", 1);
		set_path(hash, MS_EXIT_CODE, ft_itoa(128 + WTERMSIG(status)));
	}
}
