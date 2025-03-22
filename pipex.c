/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 19:08:31 by seungsch          #+#    #+#             */
/*   Updated: 2025/03/22 16:59:26 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	heardoc_pipe_setting(char **av, t_cmd *cmd, int index)
{
	cmd[index - 2].heredoc = 1;
	cmd[index - 2].limiter = ft_strjoin(av[index + 2], "\n"); // invalied read
	pipe(cmd[index - 2].hd_pipe_des);
}

static int	find_path_index(char **env)
{
	int	i;

	i = 0;
	while (env[i])
	{
		if (!(ft_strncmp(env[i], "PATH=", 5)))
			return (i);
		i++;
	}
	exit(write(1, "Path not in\n", 13));
}

static char	**path_setting(char *av, char **res)
{
	char	*temp;
	char	*path;
	char	**res_path;
	int		j;

	j = -1;
	if (av[0] != '\0' && av[0] != '/')
		temp = ft_strjoin("/", av);
	else
		temp = ft_strdup(av);
	while (res[++j] != NULL)
	{
		path = ft_strjoin(res[j], temp);
		res_path = ft_split(path, ' ');
		if (access(res_path[0], F_OK | X_OK) == 0)
		{
			free_limit_double(temp, path);
			return (res_path);
		}
		freesplit(res_path);
		free(path);
	}
	free(temp);
	return (ft_split(av, ' '));
}

static int	cmd_init(int ac, char **av, t_cmd *cmd, char **env)
{
	int		i;
	int		loop_count;
	char	**res;

	i = 2;
	loop_count = 0;
	res = ft_split(env[find_path_index(env)] + 5, ':');
	while (i < ac - 1)
	{
		cmd[i - 2].cmd = path_setting(av[i], res);
		if (ft_strcmp(av[i + 1], "<<") == 0)
		{
			heardoc_pipe_setting(av, cmd, i);
			i += 2;
		}
		i++;
		loop_count++;
	}
	freesplit(res);
	return (loop_count);
}

int	main(int ac, char **av, char **env)
{
	t_cmd	*cmd;
	pid_t	*pid;
	int		i;
	int		loop_count;

	i = 0;
	if (ac < 3)
		return (write(2, "Not enough argument\n", 21));
	cmd = (t_cmd *)ft_calloc(ac - 3, sizeof(t_cmd));
	if (cmd == NULL)
		return (0);
	loop_count = cmd_init(ac, av, cmd, env);
	pid = main_process(loop_count, av, cmd, env);
	cmd_free(cmd, ac - 3);
	while (i <= loop_count)
	{
		waitpid(pid[i], NULL, 0);
		i++;
	}
	free(pid);
}
