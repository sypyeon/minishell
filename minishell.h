/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 22:01:57 by sipyeon           #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2025/03/22 14:18:07 by seungsch         ###   ########.fr       */
=======
/*   Updated: 2025/03/22 23:44:05 by sipyeon          ###   ########.fr       */
>>>>>>> 72efaf1 (Done nothing. Changed pipex to mine. Need to study more.)
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "./libft/libft.h"

# include <errno.h>
# include <limits.h>
# include <stdbool.h>

# include <fcntl.h>
# include <unistd.h>
# include <stdio.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <stdlib.h>
# include <string.h>

# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <signal.h>

typedef struct s_cmd
{
	char			**cmd;
	int				fd[2];
	struct s_cmd	*next;
	struct s_cmd	*prev;
}				t_cmd;

typedef struct s_cmd_info
{
	int		size;
	int		in_fd;
	int		out_fd;
	int		here_doc;
	char	**path;
	char	*limiter;
	t_cmd	*head;
	t_cmd	*tail;
}				t_cmd_info;

#endif
