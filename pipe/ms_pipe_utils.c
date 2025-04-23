/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_pipe_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/18 21:37:19 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/23 18:10:14 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	exit_code_setting(t_hash *hash, int status)
{
	char	*code;

	code = NULL;
	if (WIFEXITED(status))
	{
		code = ft_itoa(WEXITSTATUS(status));
		set_path(hash, MS_EXIT_CODE, code);
	}
	else if (WIFSIGNALED(status))
	{
		code = ft_itoa(128 + WTERMSIG(status));
		write(STDOUT_FILENO, "\n", 1);
		set_path(hash, MS_EXIT_CODE, code);
	}
	free(code);
}
