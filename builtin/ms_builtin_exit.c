/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_exit.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 20:26:19 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/19 21:02:01 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"

void	ms_builtin_exit(t_hash *hash)
{
	int exit_code;

	exit_code = ft_atoi(get_path(hash, MS_EXIT_CODE));
	free_hash(hash);
	ft_putendl_fd("exit", 1);
	exit(exit_code);
}