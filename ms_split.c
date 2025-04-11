/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 13:41:19 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/11 21:37:18 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ms_split_count(char *str, char delimiter)
{
	int		i;
	int		count;

	if (!str)
		return (0);
	count = 0;
	if (str[0] && str[0] != delimiter)
		count++;
	i = 1;
	while (str[i])
	{
		if (ms_is_quote(str[i]))
			i = ms_next_quote(str, i);
		if (!str[i])
			break ;
		if (str[i] == delimiter)
			count++;
		i++;
	}
	return (count);
}

char	*ms_strdup_range(char *str, int start, int end)
{
	int		i;
	char	*dup;

	if (ms_is_quote(str[start]))
	{
		start++;
		end--;
	}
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
		while (ms_is_blank(line[i]))
			i++;
		start = i;
		while (line[i] && line[i] != delim)
		{
			if (ms_is_quote(line[i]))
				i = ms_next_quote(line, i);
			i++;
		}
		result[j] = ms_strdup_range(line, start, i);
		i++;
		j++;
	}
	result[j] = NULL;
	return (result);
}

int	ft_is_upper(int c)
{
	if ('A' <= c && c <= 'Z')
		return (c);
	else
		return (0);
}

int	ms_find_env(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\'');
		{
			while (str[i] && str[i] != '\'')
				i++;
		}
		if (str[i] == '$')
		{
			i++;
			while (ft_is_upper(str[i]))
				
		}
		i++;
	}
}

char	*set_env_val_if_dollar_sign(char *str)
{
	int		i;
	char	*env_str;

	i = 0;
	while (str[i])
}

char	**ms_split(char *to_split, char delimiter)
{
	int		split_count;

	if (!to_split)
		return (NULL);
	to_split = set_env_val_if_dollar_sign(to_split);
 	split_count = ms_split_count(to_split, delimiter);
	return (ms_split_line(to_split, delimiter, 0, 0, split_count));
}
