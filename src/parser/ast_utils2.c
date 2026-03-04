/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_utils2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hugofragnoli <hugofragnoli@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 16:04:46 by hugofragnol       #+#    #+#             */
/*   Updated: 2025/07/16 22:07:50 by hugofragnol      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	get_token_priority(t_token *token)
{
	if (token->type == AND || token->type == OR)
		return (PRIO_AND_OR);
	else if (token->type == PIPE)
		return (PRIO_PIPE);
	return (0);
}

t_token	*find_highest_priority_operator(t_token *tokens, int par_depth)
{
	t_token	*current;
	t_token	*highest_op;
	int		highest_priority;
	int		current_priority;

	init_things(&highest_priority, &current_priority, &highest_op);
	current = tokens;
	while (current)
	{
		if (current->type == P_OPEN)
			par_depth++;
		else if (current->type == P_CLOSE)
			par_depth--;
		if (par_depth == 0)
		{
			current_priority = get_token_priority(current);
			if (current_priority > 0 && current_priority >= highest_priority)
			{
				highest_priority = current_priority;
				highest_op = current;
			}
		}
		current = current->next;
	}
	return (highest_op);
}

int	get_node_type(t_token *token)
{
	if (token->type == PIPE)
		return (NODE_PIPE);
	else if (token->type == AND)
		return (NODE_AND);
	else if (token->type == OR)
		return (NODE_OR);
	else if (token->type == P_OPEN)
		return (NODE_SUBSHELL);
	return (NODE_CMD);
}
