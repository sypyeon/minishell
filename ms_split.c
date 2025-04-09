/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 13:41:19 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/10 08:52:43 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ms_split_count(char *str, char delimiter)
{
	int		i;
	int		count;
	char	quote;

	if (!str)
		return (0);
	i = 0;
	count = 0;
	while (str[i])
	{
		if (ms_is_quote(str[i]))
		{
			quote = str[i];
			i++;
			while (str[i] && str[i] != quote)
				i++;
		}
		if (!str[i])
			break ;
		if (str[i] == delimiter)
			count++;
		i++;
	}
	return (count);
}

// static int	ms_next_delimiter(char *line, char delimiter, int i)
// {
// 	i++;
// 	while (line[i])
// 	{
// 		if (line[i] != delimiter)
// 			i++;
// 		else
// 			break ;
// 	}
// 	return (i);
// }

char	*ms_strdup_range(char *str, int start, int end)
{
	int		i;
	char	*dup;

	dup = (char *)malloc(sizeof(char) * (end - start + 1));
	if (!dup)
		return (NULL);
	i = 0;
	while (start < end)
	{
		dup[i] = str[start];
		start++;
		i++;
	}
	dup[i] = '\0';
	return (dup);
}

static char	**ms_split_line(char *line, char delim, int i, int j, int s_count)
{
	int		start;
	char	**result;

	result = (char **)malloc(sizeof(char *) * (s_count + 1));
	if (!result)
		return (NULL);
	while (j < s_count)
	{
		while (line[i])
		{
			while (line[i] == ' ' || line[i] == '\t')
				i++;
			if (line[i] == '\0')
				break ;
			start = i;
			if (ms_is_quote(line[i]))
				i = ms_next_quote(line, i);
			if (line[i] == delim)
				result[j++] = ms_strdup_range(line, start, i);
		}
	}
	result[j] = NULL;
	return (result);
}

char	**ms_split(char *to_split, char delimiter)
{
	int		split_count;

	if (!to_split)
		return (NULL);
 	split_count = ms_split_count(to_split, delimiter);
	return (ms_split_line(to_split, delimiter, 0, 0, split_count));
}
