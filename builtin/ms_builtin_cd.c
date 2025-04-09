/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_cd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 23:27:36 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/09 10:45:34 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "ms_builtin.h"
#include <stdio.h>

int ms_builtin_cd(char *path)
{
	int	i;
	int	res;

	i = 0;
	if (ft_strncmp(path, "cd ", 3) == 0)
	{
		res = chdir("/usr/bin"); // 절대 주소를 입력해서 넣어야함 환경변수(파싱 필요)
		if (res == 0)
			ft_putendl_fd("성공", 1); // 주소가 잘못 입력됐을때 예외처리 구문
		else
			perror(path);
	}
	else
	{
		return (0); // "cd "까지 안 들어왔을때 예외처리 구문
	}
	return (0);
}