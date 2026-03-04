/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 23:09:40 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 10:34:12 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static t_type	set_redir_type(t_lexer *lexer);

void	token_cmd(t_lexer *lexer)
{
	char	*token;

	token = get_formated_content(lexer, lexer->input);
	flush_token(lexer, token, CMD);
}

bool	is_arg_token(t_token *last)
{
	while (last)
	{
		if (is_logic_tk(last->type))
			break ;
		if (last->type == CMD)
			return (true);
		last = last->previous;
	}
	return (false);
}

// < > >> <<
void	token_redir(t_lexer *lexer)
{
	t_type	type;
	char	*token;

	token = NULL;
	type = set_redir_type(lexer);
	while (lexer->input[lexer->i] && ft_isspace(lexer->input[lexer->i]))
		lexer->i++;
	token = get_formated_content(lexer, lexer->input);
	while (lexer->input[lexer->i] && ft_isspace(lexer->input[lexer->i]))
		lexer->i++;
	flush_token(lexer, token, type);
}

static t_type	set_redir_type(t_lexer *lexer)
{
	char	redir;

	redir = lexer->input[lexer->i];
	if (redir == lexer->input[lexer->i + 1])
	{
		lexer->i += 2;
		if (redir == '>')
			return (APPEND);
		else
			return (HERE_DOC);
	}
	else
	{
		lexer->i++;
		if (redir == '>')
			return (OUTFILE);
		else
			return (INFILE);
	}
}
