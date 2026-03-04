/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens_special.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 18:05:34 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 10:33:42 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// () && || |
void	token_special(t_lexer *lexer, char c)
{
	if (c == '|')
	{
		token_pipe_or(lexer);
		return ;
	}
	else if (c == '&')
	{
		token_ampersand(lexer);
		return ;
	}
	else if (c == '(' || c == ')')
		token_subshell(lexer);
}

void	token_subshell(t_lexer *lexer)
{
	if (lexer->input[lexer->i] == '(')
		flush_token(lexer, NULL, P_OPEN);
	else
		flush_token(lexer, NULL, P_CLOSE);
	lexer->i++;
}

void	token_ampersand(t_lexer *lexer)
{
	char	*input;

	input = lexer->input;
	if (input[lexer-> i + 1] == '&')
	{
		flush_token(lexer, NULL, AND);
		lexer->i += 2;
		return ;
	}
	else
		lexer->i++;
}

void	token_pipe_or(t_lexer *lexer)
{
	t_type	type;
	char	*input;

	input = lexer->input;
	if (input[lexer-> i + 1] == '|')
	{
		type = OR;
		lexer->i++;
	}
	else
		type = PIPE;
	lexer->i++;
	flush_token(lexer, NULL, type);
}
