/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 22:48:26 by hugofragnol       #+#    #+#             */
/*   Updated: 2025/07/18 17:08:45 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	free_token(t_token *token)
{
	if (!token)
		return ;
	free(token);
}

void	free_tokens(t_token *head)
{
	t_token	*next;

	while (head)
	{
		next = head->next;
		free_token(head);
		head = next;
	}
}

// //  Fonction pour libérer l'AST
void	free_ast(t_ast *node, int i)
{
	if (!node)
		return ;
	(void)i;
	if (node->left)
		free_ast(node->left, -1);
	if (node->right)
		free_ast(node->right, -1);
	free(node);
}

// /* Fonction auxiliaire pour diviser les tokens autour d'un opérateur */
void	split_tokens(t_token *tokens, t_token *operator, t_token **left_part,
		t_token **right_part)
{
	t_token	*prev;

	*left_part = tokens;
	*right_part = NULL;
	if (operator == tokens)
	{
		*left_part = NULL;
		*right_part = operator->next;
		operator->next = NULL;
	}
	else
	{
		prev = tokens;
		while (prev && prev->next != operator)
			prev = prev->next;
		if (prev)
		{
			prev->next = NULL;
			*right_part = operator->next;
			operator->next = NULL;
		}
	}
	return ;
}
