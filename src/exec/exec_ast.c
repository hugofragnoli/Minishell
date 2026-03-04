/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_ast.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 23:28:24 by hugofragnol       #+#    #+#             */
/*   Updated: 2025/07/18 11:59:52 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	execute_ast_node(t_shell *sh, t_ast *node)
{
	if (!node || g_signal == 130)
		return ;
	if (node->node_type == NODE_CMD)
	{
		if (!node->cmd || !node->cmd->exec_path)
			return ;
		exec_cmd(sh, node->cmd);
	}
	else if (node->node_type == NODE_PIPE)
	{
		exec_pipeline(sh, node);
		return ;
	}
	else if (node->node_type == NODE_AND)
		exec_and(sh, node);
	else if (node->node_type == NODE_OR)
		exec_or(sh, node);
	else if (node->node_type == NODE_SUBSHELL)
		exec_subshell(sh, node->left);
}

// Fonction qui parcourt l'AST et exécute chaque nœud
void	execute_ast(t_shell *sh, t_ast *root)
{
	if (!root)
		return ;
	execute_ast_node(sh, root);
}
