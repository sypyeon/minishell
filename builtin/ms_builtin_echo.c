/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_echo.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 19:39:27 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/22 20:32:44 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"

void	ms_builtin_echo(t_hash *hash, char	**str)
{
	int	i;
	int flag;

	i = 1;
	flag = 0;
	if (ms_strcmp(str[1], "-n") == 0)
	{
		flag = 1;
		i++;
	}
	while (str[i])
	{
		if (ms_strcmp(str[i], "-n") != 0 || flag == 0)
			ft_printf("%s", str[i]);
		if (str[i + 1] != NULL && ms_strcmp(str[i], "-n") != 0)
			ft_putstr_fd(" ", 1);
		i++;
	}
	if (flag == 0)
		ft_printf("\n");
	set_path(hash, MS_EXIT_CODE, "0");
}
