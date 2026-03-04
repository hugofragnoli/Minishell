/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_post_lexer.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 12:42:23 by hugofragnol       #+#    #+#             */
/*   Updated: 2025/07/18 17:22:29 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	check_pipe_parenthesis(t_token *tokens)
{
	while (tokens)
	{
		if (tokens->type == P_CLOSE || tokens->type == P_OPEN)
		{
			tokens = tokens->next;
			if (!tokens)
				break ;
			else if (tokens && tokens->type == PIPE)
				return (printf("No pipe allowed here, sorry\n"), false);
		}
		else if (tokens->type == PIPE)
		{
			tokens = tokens->next;
			if (!tokens)
				break ;
			else if (tokens && (tokens->type == P_CLOSE
					|| tokens->type == P_OPEN))
				return (printf("No pipe allowed here, sorry\n"), false);
		}
		tokens = tokens->next;
	}
	return (true);
}

bool	check_if_cmd(t_token *tokens)
{
	if (!tokens)
		return (false);
	while (tokens)
	{
		if (tokens->type == CMD)
			return (true);
		tokens = tokens->next;
	}
	ft_printf(STDERR_FILENO, "minishell : no commands found here\n");
	return (false);
}
