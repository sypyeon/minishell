/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_pwd.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 10:36:38 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/12 17:19:01 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"

void	ms_builtin_pwd()
{
	char 	*curr_dir;
	
	curr_dir = getcwd(NULL, 0);
	ft_putendl_fd(curr_dir, 1);
	free(curr_dir);
}