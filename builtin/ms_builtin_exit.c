/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_exit.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 20:26:19 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/22 03:07:48 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"

void	ms_builtin_exit(t_hash *hash, t_ms_info *info)
{
	int exit_code;

	exit_code = ft_atoi(get_path(hash, MS_EXIT_CODE));
	free_hash(hash);
	ms_free_info(info);
	ft_putendl_fd("exit", 1);
	exit(exit_code);
}