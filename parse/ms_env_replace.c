/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_env_replace.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 15:46:16 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/18 19:10:08 by sipyeon          ###   ########.fr       */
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
	else if (ms_is_upper(str[i]))
	{
		while (ms_is_upper(str[i]))
			i++;
		return (i);
	}
	else if (ms_is_num(str[i]))
		return (i);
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
	char	*temp;
	char	*result_temp;
	char	*result;
	int		s_len;

	s_len = ft_strlen(str);
	temp = ms_strdup_range(str, 0, env_i);
	result_temp = ft_strjoin(temp, env);
	free(temp);
	env_i++;
	while (ms_is_upper(str[env_i]))
			env_i++;
	temp = ms_strdup_range(str, env_i, s_len);
	result = ft_strjoin(result_temp, temp);
	free(temp);
	free(result_temp);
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

char	*set_env_val_if_dollar_sign(char *str, t_hash *hash)
{
	int		dollar_sign;
	char	*env;

	dollar_sign = ms_find_dollar_sign(str);
	if (dollar_sign == -1)
		return (str);
	while (dollar_sign >= 0)
	{
		env = ms_get_env(str, dollar_sign, hash);
		if (!env)
			break ;
		str = ms_replace_env_str(str, env, dollar_sign);
		dollar_sign = ms_find_dollar_sign(str);
	}
	return (str);
}
