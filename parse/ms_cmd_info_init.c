/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_cmd_info_init.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 13:41:19 by sipyeon           #+#    #+#             */
<<<<<<< Updated upstream
/*   Updated: 2025/04/23 17:46:25 by sipyeon          ###   ########.fr       */
=======
/*   Updated: 2025/04/23 17:42:23 by seungsch         ###   ########.fr       */
>>>>>>> Stashed changes
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "ms_parse.h"

static t_cmd	*new_cmd(char **input)
{
	t_cmd	*new;

	new = (t_cmd *)ft_calloc(sizeof(t_cmd), 1);
	if (!new)
		return (NULL);
	new->args = input;
	new->prev = NULL;
	new->next = NULL;
	return (new);
}

static void	cmd_add_back(t_ms_info *list, t_cmd *new)
{
	if (!list->head)
		list->head = new;
	else
	{
		list->tail->next = new;
		new->prev = list->tail;
	}
	list->tail = new;
}

char	*ms_convert_tab_to_space(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (ms_is_quote(str[i]))
			i = ms_next_quote(str, i);
		if (str[i] == '\0')
			return (str);
		if (str[i] == '\t')
			str[i] = ' ';
		i++;
	}
	return (str);
}

void	ms_cmd_info_init(t_ms_info *info, char *input, t_hash *hash)
{
	int		i;
	t_cmd	*cmd;
	char	*temp;
	char	*trimed;

	input = ms_convert_tab_to_space(input);
	info->path = ft_split(get_path(hash, "PATH"), ':');
	info->size = ms_check_pipe(input) + 1;
	info->args = ms_split(input, '|');
	free(input);
	if (!info->args)
	return (perror(""));
	i = 0;
	while (i < info->size)
	{
		cmd = new_cmd(ms_split(info->args[i], ' '));
		temp = ms_redir_check(info->args[i], cmd);
		ms_apply_redirection(cmd);
		trimed = ft_strtrim(temp, " \t");
		cmd->x_cmd = ms_split(trimed, ' ');
		ms_set_env_val(cmd, hash);
		free(temp);
		free(trimed);
		cmd_add_back(info, cmd);
		i++;
	}
	ms_free_split(info->args);
}
