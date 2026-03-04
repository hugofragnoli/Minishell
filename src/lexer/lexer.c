/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 11:37:47 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 12:04:52 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* Check si input vide, sinon lance boucle lexer */
void	lexer(t_shell *sh, char *prompt)
{
	t_lexer	lexer;

	ft_bzero(&lexer, sizeof (t_lexer));
	if (prompt == NULL)
		handle_ctrl_d(sh);
	lexer.input = check_prompt(sh, prompt);
	if (!lexer.input)
	{
		sh->input = NULL;
		return ;
	}
	lexer.sh = sh;
	lexer_main(&lexer);
	if (lexer.sh->tokens == NULL)
		lexer.sh->exit_code = 0;
	ft_free((void **)&lexer.input);
}

char	*check_prompt(t_shell *sh, char *prompt)
{
	char	*input;

	if (prompt[0] == '\0')
	{
		ft_free((void **)&prompt);
		return (NULL);
	}
	input = ft_strtrim(prompt, SPACES);
	if (!input || !input[0])
	{
		add_history(prompt);
		free(prompt);
		free(input);
		return (NULL);
	}
	add_history(prompt);
	free(prompt);
	if (check_entry(input) == false)
	{
		sh->exit_code = 2;
		free(input);
		return (NULL);
	}
	return (input);
}

/* Boucle principale lexer */
void	lexer_main(t_lexer *lexer)
{
	while (lexer->input[lexer->i])
	{
		if (ft_isspace(lexer->input[lexer->i]) == true)
			lexer->i++;
		else if (ft_isword(lexer->input[lexer->i]) == true)
			token_cmd(lexer);
		else if (ft_isredir(lexer->input[lexer->i]) == true)
			token_redir(lexer);
		else if (ft_isspecial(lexer->input[lexer->i]) == true)
			token_special(lexer, lexer->input[lexer->i]);
	}
}

void	flush_token(t_lexer *lexer, char *token, t_type type)
{
	t_token	*new;
	t_token	*last;

	if (!is_logic_tk(type) && token == NULL)
		return ;
	last = ft_lstlast(lexer->sh->tokens);
	if (type == CMD && token && token[0] == '\0')
	{
		free(token);
		return ;
	}
	if (type == CMD && is_arg_token(last))
		type = ARGS;
	new = ft_lstnew(type, token);
	if (!new)
	{
		free(token);
		return ;
	}
	ft_lstadd_back(&lexer->sh->tokens, new);
}
