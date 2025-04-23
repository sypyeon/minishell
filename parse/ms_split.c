/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
<<<<<<< Updated upstream
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 13:41:19 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/23 17:46:25 by sipyeon          ###   ########.fr       */
=======
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 13:41:19 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/23 17:42:23 by seungsch         ###   ########.fr       */
>>>>>>> Stashed changes
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "ms_parse.h"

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
		if (str[i] == delimiter && str[i - 1] != delimiter)
			count++;
		i++;
	}
	return (count);
}

char	*ms_strdup_range(char *str, int start, int end)
{
	int		i;
	char	*dup;

	if (end - start < 1)
		return (ft_strdup(""));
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

char	**ms_split(char *to_split, char delimiter)
{
	int		split_count;

	if (!to_split)
		return (NULL);
 	split_count = ms_split_count(to_split, delimiter);
	return (ms_split_line(to_split, delimiter, 0, 0, split_count));
}
