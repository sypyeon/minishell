/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 21:52:39 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/13 22:07:44 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**find_path(char **envp)
{
	int		i;
	char	*path;
	char	**path_split;

	i = 0;
	while (envp[i])
	{
		if (ms_strcmp(envp[i], "PATH=") == envp[i][5])
			path = ft_substr(envp[i], 5, ft_strlen(envp[i]));
		i++;
	}
	path_split = ft_split(path, ':');
	free(path);
	return (path_split);
}

int	ms_arg_count(char *s)
{
	int	i;
	int	ac;

	if (!s)
		return (0);
	i = 0;
	ac = 0;
	while (s[i])
	{
		while (s[i] == ' ' || s[i] == '\t')
			i++;
		if (s[i] == '\0')
			break ;
		ac++;
		if (ms_is_quote(s[i]))
			i = ms_next_quote(s, i);
		if (ms_is_quote(s[i]))
			i++;
		else
		{
			while (s[i] && !ms_is_blank(s[i + 1]) && !ms_is_quote(s[i]))
				i++;
		}
	}
	return (ac);
}

char	**ms_split_cmd(char *input)
{
	char	**cmd;
	char	*result;
	int		i;
	int		j;
	int		start;

	cmd = (char **)malloc(sizeof(char *) * (ms_arg_count(input) + 1));
	if (!cmd)
		return (NULL);
	if (!input)
		return (NULL);
	i = 0;
	j = 0;
	while (input[i])
	{
		while (ms_is_blank(input[i]))
			i++;
		if (input[i] == '\0')
			break;
		start = i;
		if (ms_is_quote(input[i]))
		{
			i = ms_next_quote(input, i);
			if (input[i] == '\0')
				break;
			result = ms_strdup_range(input, start, i);
			if (ms_is_quote(input[i]))
				i++;
		}
		else
		{
			while (input[i] && input[i] != ' ' && input[i] != '\t' && input[i] != '\'' && input[i] != '\"')
				i++;
			result = ms_strdup_range(input, start, i);
		}
		cmd[j] = result;
		j++;
	}
	cmd[j] = NULL;
	return (cmd);
}

int	ms_skip_quote(char *str, char quote, int i)
{
	i++;
	if (!str[i])
		return (i);
	while (str[i])
	{
		if (str[i] == quote)
			break ;
		i++;
	}
	return (i);
}

void	ms_is_input_redirection(t_cmd *cmd)
{
	int	i;

	i = 0;
	while (cmd->args[i])
	{
		if (ms_strcmp(cmd->args[i], "<"))
			cmd->in_fd = 1;
		i++;
	}
}

int	ms_is_blank(char c)
{
	return (c == ' ' || c == '\t');
}

int	ms_is_empty(char *input)
{
	int	i;

	i = 0;
	while (input[i])
	{
		if (!ms_is_blank(input[i]))
			return (0);
		i++;
	}
	return (1);
}

void	ms_prompt_loop(char **envp)
{
    char		*input;
	t_ms_info	*info;

	info = (t_ms_info *)ft_calloc(sizeof(t_ms_info), 1);
	while (1)
	{
		input = readline("minishell$ ");
		ft_bzero(info, sizeof(t_ms_info));
		if (!input || !ms_strcmp(input, "exit"))
		{
			printf("\n");
			break ;
		}
		else if (!ms_is_empty(input))
		{
			add_history(input);
			ms_cmd_info_init(info, input, envp);
			// ms_print_info(info);
			ms_run_input(info, envp);
		}
		ft_bzero(info, sizeof(t_ms_info));
		free(input);
	}
	printf("exit\n");
}

int main(int ac, char **av, char **envp)
{
	char	**parse_env;
	t_hash	hash;

	(void)ac;
	(void)av;
	init_hash(envp, &hash);
	parse_env = change_hash(hash);
	ms_prompt_loop(parse_env);
    return 0;
}
