/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_env_replace.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 15:46:16 by sipyeon           #+#    #+#             */
<<<<<<< Updated upstream
/*   Updated: 2025/04/23 18:22:49 by sipyeon          ###   ########.fr       */
=======
/*   Updated: 2025/04/23 17:54:19 by seungsch         ###   ########.fr       */
>>>>>>> Stashed changes
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "ms_parse.h"

static int    ms_search_env_arg(char *str, int i)
{
	if ((str[i] == '_' && str[i + 1] != '_'))
		return (i + 1);
	if (str[i] == '?')
		return (i + 1);
	if (ms_is_num(str[i]))
		return (i + 1);
	if (!ms_is_blank(str[i]))
	{
		while (str[i] && !ms_is_blank(str[i]))
			i++;
		return (i);
	}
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
		if (!temp)
			return (NULL);
		env = get_path(hash, temp);
		free(temp);
		return (env);
	}
	return (NULL);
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
		if (str[i] == '$' && (!ms_is_blank(str[i + 1]) || str[i + 1]))
			return (i);
		i++;
	}
	return (-1);
}

char	*ms_trim_and_replace(char *s1, char const *set)
{
	size_t	i;
	size_t	start_i;
	size_t	end_i;
	char	*new_str;

	if (!s1)
		return (ft_strdup(""));
	start_i = 0;
	while (ft_strchr(set, s1[start_i]) && s1[start_i])
		start_i++;
	end_i = ft_strlen(s1);
	while (ft_strchr(set, s1[end_i - 1]) && start_i < end_i)
		end_i--;
	new_str = (char *)malloc(sizeof(char) * (end_i - start_i + 1));
	if (!new_str)
		return (NULL);
	i = 0;
	while (i < end_i - start_i && s1[start_i + i])
	{
		new_str[i] = s1[start_i + i];
		i++;
	}
	new_str[i] = '\0';
	return (new_str);
}

void	ms_set_env_val(t_cmd *cmd, t_hash *hash)
{
	int		dollar_sign;
	int		i;
	char	*env;

	i = 0;
	while (cmd->x_cmd[i])
	{
		dollar_sign = ms_find_dollar_sign(cmd->x_cmd[i]);
		if (dollar_sign != -1)
		{
			env = ms_get_env(cmd->x_cmd[i], dollar_sign, hash);
			if (ms_is_quote(env[0]))
			env = ms_trim_and_replace(env, "\'\"");
			cmd->x_cmd[i] = ms_replace_env_str(cmd->x_cmd[i], env, dollar_sign);
		}
		i++;
	}
}
