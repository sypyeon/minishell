/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/28 16:55:21 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/03 13:16:09 by seungsch         ###   ########.fr       */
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

t_cmd	*new_cmd(char **cmd)
{
	t_cmd	*new;

	new = (t_cmd *)ft_calloc(1, sizeof(t_cmd));
	if (!new)
		return (NULL);
	new->cmd = cmd;
	new->next = NULL;
	new->prev = NULL;
	return (new);
}

void	init_params(t_cmd *cmd, char **args)
{
	int			i;

	i = 1;
	while (args[i])
	{
		if (ms_strcmp(args[i],"<") == 0)
			cmd->in_fd = open(args[i + 1], O_RDONLY);
		else if (ms_strcmp(args[i],"<<")  == 0)
		{
			cmd->here_doc = 1;
			cmd->limiter = args[i + 1];
		}
		if (ms_strcmp(args[i],">")  == 0)
			cmd->out_fd = open(args[i + 1], O_WRONLY | O_CREAT | O_TRUNC);
		else if (ms_strcmp(args[i],">>")  == 0)
			cmd->out_fd = open(args[i + 1], O_WRONLY | O_CREAT | O_APPEND);
		i++;
	}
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

void	save_cmd(t_cmd_info *list, char **args)
{
	int		i;
	t_cmd	*new;

	i = 0;
	while (args[i])
	{
		// printf("args : %s\n", args[i]);
		if (ms_strcmp(args[i], "|") == 0)
		{
			i++;
			continue ;
		}
		else if (ms_strcmp(args[i], "<") != 0 && ms_strcmp(args[i], "<<") != 0 \
		&& ms_strcmp(args[i], ">") != 0 && ms_strcmp(args[i], ">>"))
		{
			new = new_cmd(ft_split(args[i], ' '));
			init_params(new, args);
			cmd_add_back(list, new);	
		}
		else
			i++;
		i++;
	}
}
