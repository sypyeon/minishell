/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_builtin.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 10:38:00 by seungsch          #+#    #+#             */
<<<<<<< Updated upstream
/*   Updated: 2025/04/21 22:31:26 by sipyeon          ###   ########.fr       */
=======
/*   Updated: 2025/04/23 17:43:00 by seungsch         ###   ########.fr       */
>>>>>>> Stashed changes
/*                                                                            */
/* ************************************************************************** */

#ifndef MS_BUILTIN_H
# define MS_BUILTIN_H

# include "libft.h"
# include "ms_hash.h"
# include "ms_struct.h"
# include "ms_env.h"
# include "ms_parse.h"

int		ms_builtin_cd(t_hash *hash, char *command);
void	ms_builtin_pwd(t_hash *hash);
void	ms_builtin_unset(t_hash *hash, char **path);
void	ms_builtin_export(t_hash *hash, char **path);
void 	ms_builtin_env(t_hash *hash);
void	ms_builtin_echo(t_hash *hash, char **str);
<<<<<<< Updated upstream
void	ms_builtin_exit(t_hash *hash, t_ms_info *info);
=======
void	ms_builtin_exit(t_hash *hash, char *exit_num);
>>>>>>> Stashed changes

#endif