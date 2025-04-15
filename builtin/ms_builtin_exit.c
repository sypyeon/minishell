/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_exit.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 20:26:19 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/14 20:42:14 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"
#include "../hash/ms_hash.h"

void	ms_builtin_exit(t_hash *hash)
{
	free_hash(hash);
	ft_putendl_fd("exit", 1);
	exit(1);
}