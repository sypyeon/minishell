/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_cd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 23:27:36 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/25 17:26:19 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"

int	ms_builtin_cd(t_hash *hash, char *command)
{
	int	check_cwd;

	if (command == NULL)
		check_cwd = chdir(get_path(hash, "HOME"));
	else
		check_cwd = chdir(command);
	if (check_cwd == 0)
	{
		set_path(hash, "OLDPWD", get_path(hash, "PWD"));
		set_path(hash, "PWD", getcwd(NULL, 0));
		set_path(hash, MS_EXIT_CODE, ft_itoa(0));
		return (1);
	}
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd("cd: ", 2);
	ft_putendl_fd(strerror(errno), 2);
	set_path(hash, MS_EXIT_CODE, ft_itoa(0));
	return (0);
}
