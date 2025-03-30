/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/28 16:55:21 by seungsch          #+#    #+#             */
/*   Updated: 2025/03/29 16:18:24 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i])
	{
		if (s1[i] != s2[i])
			return (s1[i] - s2[i]);
		i++;
	}
	return (s1[i] - s2[i]);
}

char *skip_str(char *str)
{
	int		flag;

	flag = 0;
	if (*str == '"')
	{
		str++;
		flag = 1;	
	}
	while (flag == 1)
	{
		if (*str == '"')
			flag = 0;
		str++;
	}
	return (str);
}

void	skip_index(char *str, int *idx)
{
	int		flag;

	flag = 0;
	if (str[*idx] == '"')
	{
		(*idx)++;
		flag = 1;	
	}
	while (flag == 1)
	{
		if (str[*idx] == '"')
			flag = 0;
		(*idx)++;
	}
}