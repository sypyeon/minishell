/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_env.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 15:40:30 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/24 23:26:43 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MS_ENV_H
# define MS_ENV_H

# include "ms_hash.h"
# include "minishell.h"

void	del_path(t_hash *hash, char *key);
void	set_path(t_hash *hash, char *key, char *value);
void	add_path(t_hash *hash, char *path);
char	*get_path(t_hash *hash, char *key);

#endif
