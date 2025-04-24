/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_export.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 16:24:17 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/24 15:46:15 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"
#include "ms_free.h"

void	ms_builtin_export(t_hash *hash, char **path)
{
	int	i;
	char **parse_env;

	i = 1;
	parse_env = change_hash(*hash);
	if (path[i] == NULL)
	{
		i = 0;
		while (parse_env[i])
		{
			ft_printf("declare -x ");
			ft_putendl_fd(parse_env[i], 1);
			i++;
		}
		return ;
	}
	ms_free_split(parse_env);
	while (path[i] != NULL)
	{
		if (ms_strcmp(get_path(hash, path[i]),"") == 0)
			add_path(hash, path[i]);
		i++;
	}
	set_path(hash, MS_EXIT_CODE, "0");
}
