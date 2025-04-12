/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 13:41:19 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/12 20:25:39 by sipyeon          ###   ########.fr       */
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

int	ms_is_upper(int c)
{
	return ('A' <= c && c <= 'Z');
}

int	ms_skip_single_quote(char *str, int i)
{
	while (str[i] && str[i] != '\'')
		i++;
	if (str[i] == '\'')
		i++;
	return (i);
}

char	*ms_get_env(char *str, int start)
{
	int		i;
	char	*temp;
	char	*env;

	i = start;
	if (str[i] == '$')
	{
		i++;
		while (ms_is_upper(str[i]))
			i++;
		temp = ms_strdup_range(str, start + 1, i);
		env = getenv(temp);
		free(temp);
		return (env);
	}
	return (0);
}

char	*ms_replace_env_str(char *str, char *env, int env_i)
{
	char	*temp;
	char	*result_temp;
	char	*result;
	int		s_len;

	s_len = ft_strlen(str);
	temp = ms_strdup_range(str, 0, env_i);
	result_temp = ft_strjoin(temp, env);
	free(temp);
	// free(env);
	env_i++;
	while (ms_is_upper(str[env_i]))
			env_i++;
	temp = ms_strdup_range(str, env_i, s_len);
	result = ft_strjoin(result_temp, temp);
	free(temp);
	free(result_temp);
	return (result);
}

char	*set_env_val_if_dollar_sign(char *str)
{
	int		i;
	char	*env;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\'')
			i = ms_skip_single_quote(str, i);
		if (str[i] == '$')
		{
			env = ms_get_env(str, i);
			if (!env)
				break ;
			str = ms_replace_env_str(str, env, i);
			i = 0;
		}
		i++;
	}
	return (str);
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
	int		i;
	int		split_count;
	char	**split;

	if (!to_split)
		return (NULL);
	to_split = set_env_val_if_dollar_sign(to_split);
 	split_count = ms_split_count(to_split, delimiter);
	split = ms_split_line(to_split, delimiter, 0, 0, split_count);
	i = 0;
	return (split);
}
