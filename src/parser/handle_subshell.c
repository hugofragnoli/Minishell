/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_subshell.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/14 17:51:34 by hugofragnol       #+#    #+#             */
/*   Updated: 2025/07/18 16:22:35 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static t_ast	*ft_norme(
					t_token *after, t_ast *subshell, t_ast *right, t_ast *node);

static void	protect_prev_and_after(t_token *prev, t_token **after)
{
	if (prev)
		prev->next = NULL;
	if (after && *after)
		(*after)->previous = NULL;
}

t_token	*extract_subshell_tokens(t_token *open, t_token **after, int par_level)
{
	t_token		*current;
	t_token		*start;
	t_token		*prev;

	current = open->next;
	start = current;
	prev = NULL;
	while (current && par_level)
	{
		if (current->type == P_OPEN)
			par_level++;
		else if (current->type == P_CLOSE)
			par_level--;
		if (par_level)
		{
			prev = current;
			current = current->next;
		}
	}
	if (!current)
		return (NULL);
	*after = current->next;
	protect_prev_and_after(prev, after);
	return (start);
}

t_ast	*create_subshell_node(t_ast *subtree)
{
	t_ast	*node;

	node = malloc(sizeof(t_ast));
	if (!node)
		return (NULL);
	node->node_type = NODE_SUBSHELL;
	node->cmd = NULL;
	node->left = subtree;
	node->right = NULL;
	return (node);
}

t_ast	*handle_subshell(t_token *tokens)
{
	t_token	*after;
	t_token	*inside;
	t_ast	*subshell;

	after = NULL;
	inside = extract_subshell_tokens(tokens, &after, 1);
	if (!inside)
		return (NULL);
	subshell = create_subshell_node(build_ast(inside));
	if (!subshell)
		return (NULL);
	if (after)
		return (ft_norme(after, subshell, NULL, NULL));
	return (subshell);
}

static t_ast	*ft_norme(
			t_token *after, t_ast *subshell, t_ast *right, t_ast *node)
{
	right = build_ast(after);
	if (!right)
		return (subshell);
	node = malloc(sizeof(t_ast));
	if (!node)
		return (NULL);
	node->node_type = NODE_AND;
	node->cmd = NULL;
	node->left = subshell;
	node->right = right;
	return (node);
}
