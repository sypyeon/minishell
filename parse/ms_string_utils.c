/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_string_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 18:07:54 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/24 19:28:15 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_parse.h"
#include "libft.h"

int	ms_strcmp(char *str, char *cmp)
{
	int	i;

	if (!str || !cmp)
		return (-1);
	i = 0;
	while (str[i] && cmp[i])
	{
		if (str[i] != cmp[i])
			return (str[i] - cmp[i]);
		i++;
	}
	return (str[i] - cmp[i]);
}

int	ms_skip_single_quote(char *str, int i)
{
	i++;
	while (str[i] && str[i] != '\'')
		i++;
	if (str[i] == '\'')
		i++;
	return (i);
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

int	ms_check_pipe(char *input)
{
	int	i;
	int	pipe_line;
	
	i = 0;
	pipe_line = 0;
	while (input[i])
	{
		if (ms_is_quote(input[i]))
			i = ms_next_quote(input, i);
		if (input[i] == '|')
			pipe_line++;
		i++;
	}
	return (pipe_line);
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
		temp = ms_strdup_range(str, 1, s_len - 1);
		return (temp);
	}
	return (ft_strdup(str));
}
