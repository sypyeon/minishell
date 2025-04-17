/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 17:30:53 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/18 01:40:54 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSE_H
# define PARSE_H

# define INPUT		1
# define OUTPUT		2
# define HEREDOC	3
# define APPEND		4

# include "minishell.h"

int		ms_is_blank(char c);
int		ms_is_upper(int c);
int		ms_is_quote(char c);
int		ms_is_in_redir(char *str, int index);
int		ms_is_out_redir(char *str, int index);
int		ms_is_redir(char *str, int index);

char	*ms_redir_check(char *arg, t_cmd *cmd);

void	ms_apply_redirection(t_cmd *cmd);

int		ms_strcmp(char *str, char *cmp);
int		ms_next_quote(char *line, int i);
int		ms_check_pipe(char *input);

char	*ms_strdup_range(char *str, int start, int end);
char	**ms_split(char *to_split, char delimiter);

char	*set_env_val_if_dollar_sign(char *str, t_hash *hash);

#endif