/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 21:52:39 by sipyeon           #+#    #+#             */
/*   Updated: 2025/03/21 22:38:12 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	str_cmp_exit(char *line, char *eof)
{
	int	i;

	i = 0;
	while (line[i] && eof[i])
	{
		if (line[i] != eof[i])
			return (line[i] - eof[i]);
		i++;
	}
	return (line[i] - eof[i]);
}

int main()
{
    char* input;

    while (input)
	{
    	// readline을 사용하여 사용자 입력 받기
		input = readline("minishell ");
        printf("output: %s\n", input);
		// printf를 작동부분으로 만들기.
		if (str_cmp_exit(input, "exit") == 0)
		{
	        free(input);  // exit하기 전에 free.
			return(0);
		}
        free(input);  // readline으로 할당된 메모리는 해제.
    }
    return 0;
}

