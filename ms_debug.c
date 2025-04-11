/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_debug.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 18:03:00 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/11 14:43:40 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ms_print_info(t_ms_info *info)
{
	int	i;

	i = 0;
	while (info->args[i])
	{
		ft_printf("info->args[%d]%s\n", i, info->args[i]);
		i++;
	}
	// i = 0;
	// while (info->envp[i])
	// {
	// 	printf("%s\n", info->envp[i]);
	// 	i++;
	// }
	// i = 0;
	// while (info->path[i])
	// {
	// 	printf("%s\n", info->path[i]);
	// 	i++;
	// }
	// ft_printf("%d\n", info->size);
}
