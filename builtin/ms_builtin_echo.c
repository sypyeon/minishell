/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_echo.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 19:39:27 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/25 17:36:25 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"

void	ms_builtin_echo(t_hash *hash, t_cmd *cmd)
{
	int	i;
	int	flag;

	i = 1;
	flag = 0;
	if (ms_strcmp(cmd->x_cmd[1], "-n") == 0)
	{
		flag = 1;
		i++;
	}
	while (cmd->x_cmd[i])
	{
		ft_putstr_fd(cmd->x_cmd[i], cmd->out_fd);
		if (cmd->x_cmd[i + 1] != NULL)
			ft_putstr_fd(" ", cmd->out_fd);
		i++;
	}
	if (flag == 0)
		ft_printf("\n");
	set_path(hash, MS_EXIT_CODE, ft_itoa(0));
	return ;
}
