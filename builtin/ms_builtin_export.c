/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_export.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 16:24:17 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/25 17:26:32 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"

void	ms_export_declare(char **env)
{
	int	i;

	i = 0;
	while (env[i])
	{
		ft_printf("declare -x ");
		ft_putendl_fd(env[i], 1);
		i++;
	}
	return ;
}

void	ms_builtin_export(t_hash *hash, char **path)
{
	int		i;
	char	**parse_env;

	i = 1;
	parse_env = change_hash(*hash);
	if (parse_env[i] == NULL)
	{
		ms_export_declare(parse_env);
		return ;
	}
	ms_free_split(parse_env);
	if (ms_is_num(path[i][0]) == 0 && ms_is_blackstring(path[i]) == 0)
	{
		while (path[i] != NULL)
		{
			if (ms_strcmp(get_path(hash, path[i]), "") == 0)
				add_path(hash, path[i]);
			i++;
		}
		set_path(hash, MS_EXIT_CODE, ft_itoa(0));
	}
	else
		set_path(hash, MS_EXIT_CODE, ft_itoa(0));
	return ;
}
