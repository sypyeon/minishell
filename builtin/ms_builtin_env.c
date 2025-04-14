/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_env.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 16:55:58 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/14 19:01:58 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"
#include "./env/ms_env.h"

void ms_builtin_env(t_hash *hash)
{
	char	**parse_env;
	int		i;

	i = 0;
	parse_env = change_hash(*hash);
	while (parse_env[i] != NULL)
		ft_putendl_fd(parse_env[i], 1);
	free_split(parse_env);
	return ;
}