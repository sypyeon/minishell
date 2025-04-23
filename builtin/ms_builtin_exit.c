/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_exit.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 20:26:19 by seungsch          #+#    #+#             */
<<<<<<< Updated upstream
/*   Updated: 2025/04/23 14:24:06 by sipyeon          ###   ########.fr       */
=======
/*   Updated: 2025/04/23 18:19:59 by seungsch         ###   ########.fr       */
>>>>>>> Stashed changes
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"

<<<<<<< Updated upstream
void	ms_builtin_exit(t_hash *hash, t_ms_info *info)
=======
static int	args_num_check(char **cmd)
[
	return (cmd[0] && cmd[1]);
]

void	ms_builtin_exit(t_hash *hash, t_cmd *cmd)
>>>>>>> Stashed changes
{
	int exit_code;

	if (num_check_flag == 0)
		exit_code = ft_atoi();
	else 
		exit_code = ft_atoi(get_path(hash, MS_EXIT_CODE));
	free_hash(hash);
	ms_free_info(info);
	ft_putendl_fd("exit", 1);
	exit(exit_code);
}
