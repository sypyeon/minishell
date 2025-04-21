/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_signal.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/18 18:22:20 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/21 17:44:14 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MS_SIGNAL_H
# define MS_SIGNAL_H

# include "ms_hash.h"
# include "ms_env.h"
# include <signal.h>

extern int	g_ms_signum;

void	readline_signal_handel(void);
void	signal_lock(void);
void	signal_unlock(void);
void	heredoc_signal(void);

#endif