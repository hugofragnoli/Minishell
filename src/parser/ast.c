/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <lle-cout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 22:48:07 by hugofragnol       #+#    #+#             */
/*   Updated: 2025/07/18 01:37:55 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_ast	*build_subtree(t_token *part)
{
	if (part)
		return (build_ast(part));
	return (NULL);
}

static t_ast	*build_ast_operator(t_token *tokens)
{
	t_token	*operator;
	t_token	*left_part;
	t_token	*right_part;
	t_ast	*node;

	operator = find_highest_priority_operator(tokens, 0);
	node = malloc(sizeof(t_ast));
	if (!operator || !node)
		return (NULL);
	node->node_type = get_node_type(operator);
	node->cmd = NULL;
	split_tokens(tokens, operator, &left_part, &right_part);
	node->left = build_subtree(left_part);
	node->right = build_subtree(right_part);
	return (node);
}

static t_ast	*build_ast_sequence(t_token *tokens)
{
	t_ast	*node;
	t_token	*first;
	t_token	*rest;

	node = malloc(sizeof(t_ast));
	if (!node)
		return (NULL);
	node->node_type = NODE_AND;
	node->cmd = NULL;
	first = tokens;
	rest = tokens->next;
	tokens->next = NULL;
	node->left = build_ast(first);
	tokens->next = rest;
	node->right = build_ast(rest);
	return (node);
}

t_ast	*build_ast(t_token *tokens)
{
	if (!tokens)
		return (NULL);
	if (tokens->type == P_OPEN)
		return (handle_subshell(tokens));
	if (tokens->type == CMD && !tokens->next)
		return (create_cmd_node(tokens));
	if (find_highest_priority_operator(tokens, 0))
		return (build_ast_operator(tokens));
	if (tokens->next)
		return (build_ast_sequence(tokens));
	return (create_cmd_node(tokens));
}
