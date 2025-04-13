/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_cd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 23:27:36 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/09 20:05:04 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "ms_builtin.h"
#include <stdio.h>

int ms_builtin_cd(char *command)
{
	char	*error_char;

	error_char = NULL;
	if (chdir(command) == 0)
		return (1);
	else
	{
		perror(error_char);
		free(error_char);
	}
	return (0);
}