/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_echo.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 19:39:27 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/19 20:20:00 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_builtin.h"

void	ms_builtin_echo(t_hash *hash, char	**str)
{
	int	i;

	i = 1;
	while (str[i])
	{
		ft_printf("%s", str[i]);
		i++;
		if (str[i])
			ft_putstr_fd(" ", 1);
	}
	ft_printf("\n");
	set_path(hash, MS_EXIT_CODE, "0");
}
