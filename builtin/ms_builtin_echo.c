/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_echo.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 19:39:27 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/16 23:53:40 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"

void	ms_builtin_echo(t_hash *hash, t_cmd *str)
{
	int	i;

	i = 0;
	if (str[0] == '$')
	{
		str++;
		ft_putendl_fd(hash->hash_table[get_index(str)].head->key, 1);
	}
	while (str[i])
	{
		if (i > 0)
			ft_putstr_fd(" ", 1);
		ft_putstr_fd(str[i], 1);
		i++;
	}
}
