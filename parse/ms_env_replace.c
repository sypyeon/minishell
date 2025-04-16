/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_env_replace.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 15:46:16 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/16 23:04:58 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ms_is_upper(int c)
{
	return ('A' <= c && c <= 'Z');
}

static int	ms_skip_single_quote(char *str, int i)
{
	i++;
	while (str[i] && str[i] != '\'')
		i++;
	if (str[i] == '\'')
		i++;
	return (i);
}

static char	*ms_get_env(char *str, int start, t_hash *hash)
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
		env = get_path(hash, temp);
		ft_putendl_fd(env, 1);
		ft_putendl_fd(temp, 1);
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

char	*set_env_val_if_dollar_sign(char *str, t_hash *hash)
{
	int		i;
	char	*env;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\'')
			i = ms_skip_single_quote(str, i);
		else if (str[i] == '$')
		{
			env = ms_get_env(str, i, hash);
			if (!env)
				break ;
			str = ms_replace_env_str(str, env, i);
			i = 0;
		}
		i++;
	}
	return (str);
}
