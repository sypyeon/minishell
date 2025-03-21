/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 19:08:31 by seungsch          #+#    #+#             */
/*   Updated: 2025/03/21 21:59:58 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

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

static void	cmd_init(int ac, char **av, t_cmd *cmd, char **env)
{
	int		i;
	char	**res;

	i = 1;
	if (ac == 6 && ft_strncmp(av[1], "here_doc", 9) == 0)
	{
		cmd->heredoc = 1;
		cmd->limiter = ft_strjoin(av[2], "\n");
		pipe(cmd->hd_pipe_des);
		i++;
	}
	res = ft_split(env[find_path_index(env)] + 5, ':');
	while (++i < ac - 1)
	{
		if (cmd->heredoc)
			cmd[i - 3].cmd = path_setting(av[i], res);
		else
			cmd[i - 2].cmd = path_setting(av[i], res);
	}
	freesplit(res);
}

int	main(int ac, char **av, char **env)
{
	t_cmd	*cmd;
	pid_t	*pid;
	int		i;

	i = ac - 3;
	if (ac < 5)
		return (write(2, "Not enough argument\n", 21));
	cmd = (t_cmd *)ft_calloc(ac - 3, sizeof(t_cmd));
	if (cmd == NULL)
		return (0);
	cmd_init(ac, av, cmd, env);
	pid = main_process(ac, av, cmd, env);
	cmd_free(cmd, ac - 3);
	while (--i > -1)
		waitpid(pid[i], NULL, 0);
	free(pid);
}
