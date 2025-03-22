/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_process.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/12 16:43:06 by seungsch          #+#    #+#             */
/*   Updated: 2025/03/22 17:08:41 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	dup_setting(int fd1, int fd2)
{
	dup2(fd1, STDIN_FILENO);
	dup2(fd2, STDOUT_FILENO);
}

void	pipe_setting(t_cmd *cmd, int idx, char **av, int size)
{
	int	fd;

	if (idx == 0)
	{
		fd = open(av[1], O_RDONLY);
		if (fd < 0)
			exit_on_error(cmd, size, av[1]);
		if (size == 1)
			dup_setting(fd, \
			open(av[size + 2], O_CREAT | O_WRONLY | O_TRUNC, 0644));
		else
			dup_setting(fd, cmd[idx].pipe_des[1]);
		close(fd);
	}
	else if (idx == size - 1)
	{
		fd = open(av[size + 2], O_CREAT | O_WRONLY | O_TRUNC, 0644);
		if (fd < 0)
			exit_on_error(cmd, size, av[size + 2]);
		dup_setting(cmd[idx - 1].pipe_des[0], fd);
		close(fd);
	}
	else
		dup_setting(cmd[idx - 1].pipe_des[0], cmd[idx].pipe_des[1]);
	pipe_close(cmd, size);
}

void	hd_pipe_setting(t_cmd *cmd, int idx, char **av, int size)
{
	int		fd;
	char	buf[100000];

	if (idx == 0)
	{
		while (1)
		{
			fd = read(STDIN_FILENO, buf, 100000);
			buf[fd] = '\0';
			if (ft_strncmp(buf, cmd->limiter, ft_strlen(cmd->limiter) + 1) == 0)
				break ;
			write(cmd[idx].hd_pipe_des[1], buf, fd);
		}
		dup_setting(cmd[idx].hd_pipe_des[0], cmd[idx].pipe_des[1]);
	}
	else if (idx == 1)
	{
		fd = open(av[size * 2], O_CREAT | O_WRONLY | O_APPEND, 0644);
		if (fd < 0)
			exit_on_error(cmd, size, av[size + 2]);
		dup_setting(cmd[idx - 1].pipe_des[0], fd);
		close(fd);
	}
	pipe_close(cmd, size);
}

void	process(t_cmd *cmd, int idx, char **env, int size)
{
	if (cmd[idx].cmd == NULL)
	{
		cmd_free(cmd, size);
		exit(2);
	}
	if (execve(cmd[idx].cmd[0], cmd[idx].cmd, env) < 0)
		exit_on_error(cmd, size, cmd[idx].cmd[0]);
}

pid_t	*main_process(int loop_count, char **av, t_cmd *cmd, char **env)
{
	int		i;
	pid_t	*pid;

	i = 0;
	pid = (pid_t *)ft_calloc(loop_count, sizeof(pid_t));
	while (i < loop_count)
	{
		pipe(cmd[i].pipe_des);
		pid[i] = fork();
		if (pid[i] == 0)
		{
			free(pid);
			if (cmd->heredoc == 1)
				hd_pipe_setting(cmd, i, av, loop_count);
			else
				pipe_setting(cmd, i, av, loop_count);
			process(cmd, i, env, loop_count);
		}
		else
			limit_pipe_close(cmd[i - 1].pipe_des[0], cmd[i - 1].pipe_des[1]);
		i++;
	}
	pipe_close(cmd, loop_count);
	return (pid);
}
