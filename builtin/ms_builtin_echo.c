/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin_echo.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 19:39:27 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/17 18:51:24 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_struct.h"
#include "ms_builtin.h"

void	ms_builtin_echo(char	**str)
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
}
