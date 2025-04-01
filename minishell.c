/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 21:52:39 by sipyeon           #+#    #+#             */
/*   Updated: 2025/03/31 01:16:18 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	px_free_node(t_cmd *node)
{
	int	i;

	i = 0;
	if (!node->cmd)
		return ;
	while (node->cmd[i])
	{
		free(node->cmd[i]);
		i++;
	}
	free(node->cmd);
}

void	px_free_info(t_cmd_info *list)
{
	int		i;
	t_cmd	*node;
	t_cmd	*to_free;

	node = list->head;
	while (node)
	{
		to_free = node;
		px_free_node(to_free);
		node = node->next;
		free(to_free);
	}
	free(list->limiter);
	i = 0;
	while (list->path[i])
	{
		free(list->path[i]);
		i++;
	}
	free(list->path);
}

void	px_close_fd(t_cmd *node, t_cmd_info *list)
{
	if (node->fd[0])
		close(node->fd[0]);
	if (node->fd[1])
		close(node->fd[1]);
	if (list->in_fd)
		close(list->in_fd);
	if (list->out_fd)
		close(list->out_fd);
}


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

void	access_check(t_cmd_info *info, char **path)
{
	int		i;
	char	*acs;
	char	*temp;
	t_cmd	*cmd;

	cmd = info->head;
	while (cmd)
	{
		i = 0;
		while (path[i])
		{
			temp = ft_strjoin("/", cmd->cmd[0]);
			acs = ft_strjoin(path[i], temp);
			free(temp);
			if (access(acs, X_OK) == 0)
			{
				free(cmd->cmd[0]);
				cmd->cmd[0] = acs;
			}
			else
			free(acs);
			i++;
		}
		cmd = cmd->next;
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

void	ms_child_execve(t_cmd *cmd, t_cmd_info *info)
{
	if (cmd->prev)
	{
		dup2(cmd->prev->fd[0], STDIN_FILENO);
		close(cmd->prev->fd[0]);
		close(cmd->prev->fd[1]);
	}
	else
		dup2(info->in_fd, STDIN_FILENO);
	close(info->in_fd);
	if (cmd->next)
	{
		dup2(cmd->fd[1], STDOUT_FILENO);
		close(cmd->fd[0]);
		close(cmd->fd[1]);
	}
	else
		dup2(info->out_fd, STDOUT_FILENO);
	close(info->out_fd);
	if (execve(cmd->cmd[0], cmd->cmd, info->envp) == -1)
	{
		perror(cmd->cmd[0]);
		px_free_info(info);
		exit(errno);
	}
}

void	ms_cmd_child(t_cmd *cmd, t_cmd_info *info, pid_t *pid)
{
	int	i;

	i = 0;
	while (cmd)
	{
		if (cmd->next)
			pipe(cmd->fd);
		pid[i] = fork();
		if (pid[i] == 0)
		{
			free(pid);
			ms_child_execve(cmd, info);
		}
		if (cmd->prev)
		{
			close(cmd->prev->fd[0]);
			close(cmd->prev->fd[1]);
		}
		cmd = cmd->next;
		i++;
	}
}

void	ms_wait_child(t_cmd_info *list, pid_t *pid)
{
	int	i;

	i = 0;
	while (i < list->size)
	{
		waitpid(pid[i], NULL, 0);
		i++;
	}
}

void	ms_run_input(t_cmd_info *info)
{
	pid_t	*pid;

	pid = (pid_t *)ft_calloc(sizeof(pid_t), info->size);
	access_check(info, info->path);
	ms_cmd_child(info->head, info, pid);
	ms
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

int	ms_check_pipe(char *input)
{
	int	i;
	int	pipe_line;
	
	i = 0;
	pipe_line = 0;
	while (input[i])
	{
		if (input[i] == '|')
			pipe_line++;
		i++;
	}
	return (pipe_line);
}

t_cmd	*new_cmd(char **cmd)
{
	t_cmd	*new;

	new = (t_cmd *)ft_calloc(sizeof(t_cmd), 1);
	if (!new)
		return (NULL);
	new->cmd = cmd;
	return (new);
}

void	cmd_add_back(t_cmd_info *list, t_cmd *new)
{
	if (!list->head)
		list->head = new;
	else
	{
		list->tail->next = new;
		new->prev = list->tail;
	}
	list->tail = new;
	list->size++;
}

void	save_cmd(t_cmd_info *info)
{
	int		i;
	t_cmd	*new;

	i = 0;
	if (info->here_doc)
		i++;
	while (i < info->size)
	{
		new = new_cmd(ms_split_args(info->args[i]));
		if (!new->cmd[0])
		{
			free(new->cmd);
			new->cmd = (char **)ft_calloc(2, sizeof(char *));
			new->cmd[0] = ft_strdup("");
		}
		cmd_add_back(info, new);
		i++;
	}
}

void	ms_cmd_info_init(t_cmd_info *info, char *input, char **envp)
{
	int		i;
	t_cmd	*cmd;

	info->path = find_path(envp);
	info->envp = envp;
	info->size = ms_check_pipe(input) + 1;
	info->args = ft_split(input, '|');
	if (!info->args)
		return (perror(""));
	i = 0;
	while (i < info->size)
	{
		cmd = new_cmd(ms_split_args(info->args[i]));
		cmd_add_back(info, cmd);
		i++;
	}
}

void	ms_print_info(t_cmd_info *info)
{
	int	i;

	i = 0;
	while (info->args[i])
	{
		printf("%s\n", info->args[i]);
		i++;
	}
	i = 0;
	while (info->envp[i])
	{
		printf("%s\n", info->envp[i]);
		i++;
	}
	i = 0;
	while (info->path[i])
	{
		printf("%s\n", info->path[i]);
		i++;
	}
	printf("%d\n", info->size);
}

void	ms_prompt_loop(char **envp)
{
    char		*input;
	t_cmd_info	*info;

    while (1)
	{
		input = readline("minishell$ ");
		info = (t_cmd_info *)ft_calloc(sizeof(t_cmd_info), 1);
		if (!input)
		{
			printf("\n");
			break ;
		}
		else if (!ft_is_empty(input))
		{
			ms_cmd_info_init(info, input, envp);
			add_history(input);
			ms_print_info(info);
			ms_run_input(info);
		}
		free(input);
    }
	printf("exit\n");
}

int main(int ac, char **av, char **envp)
{
	(void) ac;
	(void) av;
	ms_prompt_loop(envp);
    return 0;
}

