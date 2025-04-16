/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_cd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 23:27:36 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/16 21:52:30 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"
#include "./env/ms_env.h"

int ms_builtin_cd(t_hash *hash, char *command)
{
	char	*error_char;
	int		check_cwd;

	error_char = NULL;
	if (command == NULL)
		check_cwd = chdir(get_path(hash, "HOME"));
	else
		check_cwd = chdir(command);
	if (check_cwd == 0)
	{
		set_path(hash, "OLDPWD", get_path(hash, "PWD"));
		set_path(hash, "PWD", getcwd(NULL, 0));
		return (1);
	}
	return (0);
}
