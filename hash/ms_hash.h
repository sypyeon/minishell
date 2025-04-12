/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_hash.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/10 21:13:07 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/12 16:44:51 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MS_HASH_H
# define MS_HASH_H

#include <unistd.h>
#include <stdlib.h>
#include <string.h>

# define HASH_POW 31
# define HASH_SIZE 53

typedef struct s_hash_node
{
	char *key;
	char *value;
	struct s_hash_node *next;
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

char	**ft_split(char const *s, char c);
void	ft_bzero(void *s, size_t n);
void	*ft_calloc(size_t nmemb, size_t size);
void	free_split(char **temp);
#endif