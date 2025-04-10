/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_hash.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/10 21:13:07 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/10 21:38:16 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MS_HASH_H
# define MS_HASH_H

# define HASH_POW 31
# define HASH_SIZE 53

typedef struct s_hash_node
{
	char *key;
	char *value;
	s_hash_node *next;
} t_hash_node;

typedef struct s_hash_list
{
	t_hash_node *head;
	t_hash_node *tail;
} t_hash_list;

typedef struct s_hash
{
	t_hash_list hash_table[HASH_SIZE];
} t_hash;

#endif