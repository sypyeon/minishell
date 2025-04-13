/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_hash_free.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/12 16:38:46 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/13 15:45:52 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_hash.h"

void	free_split(char **temp)
{
	int	i;

	if (temp == NULL)
		return ;
	i = -1;
	while (temp[++i])
		free(temp[i]);
	free(temp);
}
