/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 18:11:30 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 11:31:52 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	parser(t_shell *sh)
{
	if (!sh->tokens)
		return ;
	if (check_error_lexer(sh->tokens) == 1)
		ft_lstclear(&sh->tokens);
	make_cmd_configs(&sh->tokens, sh->tokens);
	save_token_list(sh);
	if (handle_ambiguous_redir(sh->save) == true)
		another_one(sh);
	manage_here_docs(sh->tokens);
	if (g_signal == 130)
		another_one(sh);
}

void	save_token_list(t_shell *sh)
{
	t_token	*cur;
	int		len;
	int		i;

	i = 0;
	cur = sh->tokens;
	len = ft_lstsize(cur);
	sh->save = ft_calloc(len + 1, sizeof (t_token *));
	while (cur != NULL)
	{
		sh->save[i] = cur;
		cur = cur->next;
		i++;
	}
}

void	make_cmd_configs(t_token **head, t_token *tokens)
{
	t_token	*start;

	start = NULL;
	while (tokens)
	{
		while (tokens && is_logic_tk(tokens->type))
			tokens = tokens->next;
		if (tokens)
		{
			start = tokens;
			while (tokens && !is_logic_tk(tokens->type))
				tokens = tokens->next;
			new_cmd_config(head, start, tokens);
		}
	}
}

void	consume_token(t_token **head, t_token *token)
{
	if (token->type == CMD)
		return ;
	if (token->previous)
		token->previous->next = token->next;
	else
		*head = token->next;
	if (token->next)
		token->next->previous = token->previous;
	free(token);
}

int	check_error_lexer(t_token *tokens)
{
	if (check_pipe_parenthesis(tokens) == false)
		return (1);
	else if (check_if_cmd(tokens) == false)
		return (1);
	return (0);
}
