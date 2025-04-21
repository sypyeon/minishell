/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_env_replace.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 15:46:16 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/20 17:43:35 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parse.h"

static int	ms_search_env_arg(char *str, int i)
{
	if (ms_is_lower(str[i]))
	{
		while (str[i] && !ms_is_blank(str[i]))
			i++;
		return (i);
	}
	if (ms_is_upper(str[i]))
	{
		while (ms_is_upper(str[i]))
			i++;
		return (i);
	}
	if (ms_is_num(str[i]))
		return (i + 1);
	if ((str[i] == '_' && str[i + 1] != '_'))
		return (i + 1);
	if (str[i] == '?')
		return (i + 1);
	return (-1);
}

static char	*ms_get_env(char *str, int start, t_hash *hash)
{
	int		i;
	char	*temp;
	char	*env;

	i = start;
	if (str[i] == '$')
	{
		i = ms_search_env_arg(str, i + 1);
		temp = ms_strdup_range(str, start + 1, i);
		env = get_path(hash, temp);
		free(temp);
		return (env);
	}
	return (0);
}

static char	*ms_replace_env_str(char *str, char *env, int env_i)
{
	char	*front;
	char	*back;
	char	*temp;
	char	*result;

	front = ms_strdup_range(str, 0, env_i);
	temp = ft_strjoin(front, env);
	free(front);
	env_i = ms_search_env_arg(str, env_i + 1);
	back = ms_strdup_range(str, env_i, ft_strlen(str));
	result = ft_strjoin(temp, back);
	free(temp);
	free(back);
	free(str);
	return (result);
}

static int	ms_find_dollar_sign(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\'')
			i = ms_skip_single_quote(str, i);
		else if (str[i] == '\"')
		{
			while (str[i])
			{
				i++;
				if (str[i] == '$')
					return (i);
				if (str[i] == '\"')
					break ;
			}
		}
		if (str[i] == '$')
			return (i);
		i++;
	}
	return (-1);
}

char	*set_env_val_if_dollar_sign(char *input, t_hash *hash)
{
	int		dollar_sign;
	char	*env;

	dollar_sign = ms_find_dollar_sign(input);
	if (dollar_sign == -1)
		return (input);
	while (dollar_sign >= 0)
	{
		env = ms_get_env(input, dollar_sign, hash);
		if (ms_is_quote(env[0]))
			env = ft_strtrim(env, "\'\"");
		input = ms_replace_env_str(input, env, dollar_sign);
		dollar_sign = ms_find_dollar_sign(input);
	}
	return (input);
}
