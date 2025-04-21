/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_free_function.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/20 13:45:30 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/20 17:30:45 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void    ms_free_split(char **split)
{
    int i;

    i = 0;
    if (!split)
        return ;
    while (split[i])
    {
        free(split[i]);
        i++;
    }
    free(split);
}

void    ms_free_cmd(t_cmd *cmd)
{
    while (cmd)
    {
        ms_free_split(cmd->x_cmd);
        ms_free_split(cmd->args);
        ms_free_split(cmd->redir_info);
        if (cmd->limiter)
            free(cmd->limiter);
        cmd = cmd->next;
    }
}
