/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_cd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 23:27:36 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/15 15:35:16 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"
#include "./env/ms_env.h"

int ms_builtin_cd(t_hash *hash, char *command)
{
	char	*error_char;

	error_char = NULL;
	if (chdir(command) == 0)
		return (set_path(hash, "PWD", getcwd(NULL, 0)), 1);
	else
	{
		perror(error_char);
		free(error_char);
	}
	return (0);
}
