/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 23:56:08 by hugofragnol       #+#    #+#             */
/*   Updated: 2025/07/18 17:11:41 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	collect_pipeline_cmds(t_ast *node, t_cmd **cmds, int idx)
{
	if (!node)
		return (idx);
	if (node->node_type == NODE_PIPE)
	{
		if (node->left)
			idx = collect_pipeline_cmds(node->left, cmds, idx);
		if (node->right)
			idx = collect_pipeline_cmds(node->right, cmds, idx);
	}
	else if (node->node_type == NODE_CMD)
		cmds[idx++] = node->cmd;
	else if (node->node_type == NODE_OR || node->node_type == NODE_AND)
	{
		if (node->left)
			idx = collect_pipeline_cmds(node->left, cmds, idx);
	}
	else if (node->node_type == NODE_SUBSHELL)
	{
		if (node->left)
			idx = collect_pipeline_cmds(node->left, cmds, idx);
	}
	else
		return (idx);
	return (idx);
}

int	count_pipeline_cmds_rec(t_ast *node)
{
	if (!node)
		return (0);
	if (node->node_type == NODE_PIPE)
		return (count_pipeline_cmds_rec(node->left)
			+ count_pipeline_cmds_rec(node->right));
	if (node->node_type == NODE_CMD)
		return (1);
	if (node->node_type == NODE_SUBSHELL)
		return (count_pipeline_cmds_rec(node->left)
			+ count_pipeline_cmds_rec(node->right));
	return (0);
}
