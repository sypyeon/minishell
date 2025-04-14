/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_export.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 16:24:17 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/14 18:51:56 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"
#include "./env/ms_env.h"

void	ms_builtin_export(t_hash *hash, char **path)
{
	int	i;

	i = 1;
	while (path[i] != NULL)
	{
		add_path(hash, path[i]);
		i++;
	}
}