/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 21:52:39 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/15 16:09:03 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ms_is_blank(char c)
{
	return (c == ' ' || c == '\t');
}

int	ms_is_empty(char *input)
{
	int	i;

	i = 0;
	while (input[i])
	{
		if (!ms_is_blank(input[i]))
			return (0);
		i++;
	}
	return (1);
}

void	ms_prompt_loop(t_hash *hash)
{
    char		*input;
	t_ms_info	*info;
	
	info = (t_ms_info *)ft_calloc(sizeof(t_ms_info), 1);
	while (1)
	{
		input = readline("minishell$ ");
		ft_bzero(info, sizeof(t_ms_info));
		if (!ms_is_empty(input))
		{
			add_history(input);
			ms_cmd_info_init(info, input, \
			(hash->hash_table[get_index("PATH")].head->value));
			ms_run_input(info, hash);
		}
		ft_bzero(info, sizeof(t_ms_info));
		free(input);
	}
	printf("exit\n");
}

int main(int ac, char **av, char **envp)
{
	t_hash	hash;

	(void)ac;
	(void)av;
	init_hash(envp, &hash);
	ms_prompt_loop(&hash);
    return 0;
}
