/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_cd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 23:27:36 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/09 13:46:56 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "ms_builtin.h"
#include <stdio.h>

int ms_builtin_cd(char *command)
{
	int		res;
	char	*path;
	char	*error_char;

	error_char = NULL;
	if (ft_strncmp(command, "cd ", 3) == 0)
	{
		path = ft_strdup(command + 3);
		res = chdir(command); // 따옴표로 주소가 들어올때 처리 필요
		if (res == -1)
		{
			error_char = ft_strjoin("minishell :", command);
			perror(error_char);
		}
		free(error_char);
		free(path);
	}
	else
		return (0); // "cd "까지 안 들어왔을때 예외처리 구문
	return (1);
}