/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_cmd_node.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 17:10:57 by hfragnol          #+#    #+#             */
/*   Updated: 2025/07/16 15:31:12 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_ast	*create_cmd_node(t_token *tokens)
{
	t_ast	*node;

	if (!tokens || !tokens->cmd)
		return (NULL);
	node = malloc(sizeof(t_ast));
	if (!node)
		return (NULL);
	node->node_type = NODE_CMD;
	node->cmd = tokens->cmd;
	node->left = NULL;
	node->right = NULL;
	return (node);
}
