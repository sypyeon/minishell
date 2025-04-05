/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 22:01:57 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/05 18:44:32 by sipyeon          ###   ########.fr       */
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
	char			**x_cmd;
	char			**args;
	int				redir;
	int				cmd_idx;
	int				fd[2];
	int				in_fd;
	int				out_fd;
	int				here_doc;
	int				append_redir;
	char			*limiter;
	struct s_cmd	*next;
	struct s_cmd	*prev;
}				t_cmd;

typedef struct s_cmd_info
{
	int		size;
	char	**args;
	char	**envp;
	char	**path;
	t_cmd	*head;
	t_cmd	*tail;
}				t_cmd_info;

int		ft_strcmp(char *str, char *cmp);

#endif