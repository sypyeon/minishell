/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_pwd.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 10:36:38 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/19 20:20:20 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"

void	ms_builtin_pwd(t_hash *hash)
{
	char 	*curr_dir;
	
	curr_dir = hash->hash_table[get_index("PWD")].head->value;
	ft_putendl_fd(curr_dir, 1);
	set_path(hash, MS_EXIT_CODE, "0");
	return	;
}
