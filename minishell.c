/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 21:52:39 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/13 16:20:39 by seungsch         ###   ########.fr       */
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
			while (s[i] && s[i] != ' ' && s[i] != '\t' && s[i] != '\''
				&& s[i] != '\"')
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
			break ;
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
			while (input[i] && input[i] != ' ' && input[i] != '\t'
				&& input[i] != '\'' && input[i] != '\"')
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
			args[0] = cmd;
		}
		else
			free(cmd);
		i++;
	}
}

t_cmd_info *tmp_func()
{
	static t_cmd_info tmp[5];
	static t_cmd cmd[10];

	ft_bzero(&tmp, sizeof(t_cmd_info) * 5);
	ft_bzero(&cmd, sizeof(t_cmd) * 10);
	tmp[0].size = 2;
	tmp[0].head = cmd+0;
	tmp[0].head->cmd = ft_split("cat -e", ' ');
	tmp[0].head->in_fd = open("infile", O_RDONLY);
	tmp[0].head->next = cmd+1;
	tmp[0].head->next->prev = cmd+0;
	tmp[0].head->next->cmd = ft_split("wc -l", ' ');
	tmp[0].head->next->out_fd = open("output", O_CREAT | O_WRONLY | O_TRUNC, 0644);

	tmp[1].size = 2;
	tmp[1].head = cmd+2;
	tmp[1].head->cmd = ft_split("cat -e", ' ');
	tmp[1].head->in_fd = open("infile", O_RDONLY);
	tmp[1].head->out_fd = open("output2", O_CREAT | O_WRONLY | O_TRUNC, 0644);
	tmp[1].head->next = cmd+3;
	tmp[1].head->next->cmd = ft_split("wc -l", ' ');
	tmp[1].head->next->in_fd = open("infile", O_RDONLY);
	tmp[1].head->next->out_fd = open("output3", O_CREAT | O_WRONLY | O_TRUNC, 0644);

	tmp[2].size = 1;
	tmp[2].head = cmd+4;
	tmp[2].head->cmd = ft_split("cat -e", ' ');
	tmp[2].head->here_doc = 1;
	tmp[2].head->limiter = "eof";
	tmp[2].head->out_fd = open("output", O_CREAT | O_WRONLY | O_TRUNC, 0644);

	tmp[3].size = 2;
	tmp[3].head = cmd+5;
	tmp[3].head->cmd = ft_split("cat -e", ' ');
	tmp[3].head->here_doc = 1;
	tmp[3].head->limiter = "eof";
	tmp[3].head->next = cmd+6;
	tmp[3].head->next->cmd = ft_split("wc -l", ' ');
	tmp[3].head->next->out_fd = open("output", O_CREAT | O_WRONLY | O_TRUNC, 0644);
	return (tmp);
}

void	ms_run_input(char *input, char **path, char **envp)
{
	char		**args;
	t_cmd_info	*cmd_info;
	t_cmd_info	*tmp = tmp_func();

	cmd_info = (t_cmd_info *)ft_calloc(1, sizeof(t_cmd_info));
	cmd_info = &tmp[atoi(input)];
	args = ms_split_args(input);
	if (ms_strcmp(args[0], "cd") == 0)
	{
		if (args[1] != NULL)
			ms_builtin_cd(args[1]);
		return ;
	}
	else if (ms_strcmp(args[0], "pwd") == 0)
	{
		ms_builtin_pwd(args[0]);
		return ;
	}
	access_check(cmd_info->head->cmd, path);
	access_check(cmd_info->head->next->cmd, path);
	main_pipe(cmd_info, envp);	
	// save_cmd(cmd_info, args);
	// ms_execute_cmd(args, envp);
	(void)envp;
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
		if (ms_strcmp(input, "exit") == 0)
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

int	main(int ac, char **av, char **envp)
{
	char	**path;
	char	**parse_env;
	t_hash	hash;

	(void)ac;
	(void)av;
	init_hash(envp, &hash);
	parse_env = change_hash(hash);
	path = find_path(parse_env);
	ms_prompt_loop(path, envp);
	return (0);
}
