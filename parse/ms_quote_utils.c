/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_quote_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 15:17:33 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/14 16:35:14 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ms_is_quote(char c)
{
	return (c == '\'' || c == '\"');
}

int	ms_next_quote(char *line, int i)
{
	char	quote;

	quote = line[i];
	while (line[i])
	{
		i++;
		if (line[i] == quote)
			break ;
	}
	return (i);
}

char	*ms_remove_quote(char *str)
{
	int		s_len;
	char	*temp;
	
	if (!str)
		return (NULL);
	s_len = ft_strlen(str);
	if (ms_is_quote(str[0]) && ms_is_quote(str[s_len - 1]))
	{
		temp = ms_strdup_range(str, 1, s_len - 2);
		free (str);
		return (temp);
	}
	return (str);
}
