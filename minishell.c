/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 21:52:39 by sipyeon           #+#    #+#             */
/*   Updated: 2025/03/27 14:46:01 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ms_strcmp(char *str, char *cmp)
{
	int	i;

	if (!str || !cmp)
		return (0);
	i = 0;
	while (str[i] && cmp[i])
	{
		if (str[i] != cmp[i])
			return (str[i] - cmp[i]);
		i++;
	}
	return (str[i] - cmp[i]);
}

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

int	ms_arg_count(char const *s)
{
	int	i;
	int	ac;
	int	quote;

	i = 0;
	ac = 0;
	while (s[i])
	{
		while (s[i] == ' ' || s[i] == '\t')
			i++;
		if (s[i] == '\0')
			break ;
		ac++;
		if (s[i] == '\'' || s[i] == '\"')
		{
			quote = s[i];
			i++;
			while (s[i] && s[i] != quote)
				i++;
			if (!s[i])
				return (-1);
			i++;
		}
		else
		{
			while (s[i] && s[i] != ' ' && s[i] != '\t' && s[i] != '\'' && s[i] != '\"')
				i++;
		}
	}
	return (ac);
}

char	*ms_strdup_range(const char *str, int start, int end)
{
	char	*word;
	int		i;

	word = (char *)malloc(sizeof(char) * (end - start + 1));
	if (!word)
		return (NULL);
	i = 0;
	while (start < end)
		word[i++] = str[start++];
	word[i] = '\0';
	return (word);
}

char	**ms_split_args(char const *input)
{
	char	**result;
	int		i;
	int		j;
	int		start;
	char	quote;

	result = (char **)malloc(sizeof(char *) * (ms_arg_count(input) + 1));
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	while (input[i])
	{
		while (input[i] == ' ' || input[i] == '\t')
			i++;
		if (input[i] == '\0')
			break;
		start = i;
		if (input[i] == '\'' || input[i] == '\"')
		{
			quote = input[i++];
			start = i;
			while (input[i] && input[i] != quote)
				i++;
			result[j++] = ms_strdup_range(input, start, i);
			if (input[i] == quote)
				i++;
		}
		else
		{
			while (input[i] && input[i] != ' ' && input[i] != '\t' && input[i] != '\'' && input[i] != '\"')
				i++;
			result[j++] = ms_strdup_range(input, start, i);
		}
	}
	result[j] = NULL;
	return (result);
}

void	access_check(char **args, char **path)
{
	int		i;
	char	*cmd;
	char	*temp;

	i = 0;
	while (path[i])
	{
		temp = ft_strjoin("/", args[0]);
		cmd = ft_strjoin(path[i], temp);
		free(temp);
		if (access(cmd, X_OK) == 0)
		{
			free(args[0]);
			printf("PATH=%s\n", cmd);
			args[0] = cmd;
		}
		else
			free(cmd);
		i++;
	}
}

void	ms_execute_cmd(char **args, char **envp)
{
	pid_t	pid;

	pid	= fork();
	if (pid == 0)
	{
		if (execve(args[0], args, envp) == -1)
		{
			perror(args[0]);
			exit(errno);
		}
	}
	else
		waitpid(pid, NULL, 0);
}

void	ms_run_input(char *input, char **path, char **envp)
{
	char	**args;

	args = ms_split_args(input);
	access_check(args, path);
	ms_execute_cmd(args, envp);
}

int	ft_isblank(char c)
{
	return (c == ' ' || c == '\t');
}

int	ft_is_empty(char *input)
{
	int	i;

	i = 0;
	while (input[i])
	{
		if (!ft_isblank(input[i]))
			return (0);
		i++;
	}
	return (1);
}

void	ms_prompt_loop(char **path, char **envp)
{
    char	*input;

    while (1)
	{
		input = readline("minishell$ ");
		if (!input)
		{
			printf("\n");
			break ;
		}
		else if (!ft_is_empty(input))
		{
			ms_run_input(input, path, envp);
			add_history(input);
		}
		free(input);
    }
	printf("exit\n");
}

int main(int ac, char **av, char **envp)
{
	char	**path;

	(void) ac;
	(void) av;
	path = find_path(envp);
	ms_prompt_loop(path, envp);
    return 0;
}

