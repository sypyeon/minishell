/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 21:52:39 by sipyeon           #+#    #+#             */
/*   Updated: 2025/03/21 23:53:32 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	str_cmp_exit(char *line, char *exit)
{
	int	i;

	i = 0;
	while (line[i] && exit[i])
	{
		if (line[i] != exit[i])
			return (line[i] - exit[i]);
		i++;
	}
	return (line[i] - exit[i]);
}

void	check_line(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if ()
	}
}

int main()
{
    char* line;

    while (line)
	{
		line = readline("minishell ");
		if (str_cmp_exit(line, "exit") == 0)
		{
	        free(line);
			return(0);
		}
		check_line(line);
        free(line);
    }
    return 0;
}

