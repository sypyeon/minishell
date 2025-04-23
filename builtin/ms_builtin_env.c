/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_env.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 16:55:58 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/23 17:58:28 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"

void ms_builtin_env(t_hash *hash)
{
	char	**parse_env;
	int		i;

	i = 0;
	parse_env = change_hash(*hash);
	while (parse_env[i] != NULL)
	{
		if (ft_strncmp(parse_env[i], "?=", 2) == 0 || \
		ft_strncmp(parse_env[i], "0=", 2) == 0)
		{
			i++;
			continue ;
		}
		ft_putendl_fd(parse_env[i], 1);
		i++;
	}
	set_path(hash, MS_EXIT_CODE, "0");
	free_split(parse_env);
	return ;
}
