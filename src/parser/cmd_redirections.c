/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_redirections.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <lle-cout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 15:32:22 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/06 21:40:34 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	add_redirection(t_token *token, t_cmd *cmd)
{
	if (token->type == OUTFILE)
		new_file(token->token, &cmd->redir, OUTFILE);
	if (token->type == APPEND)
		new_file(token->token, &cmd->redir, APPEND);
	if (token->type == INFILE)
		new_file(token->token, &cmd->redir, INFILE);
	if (token->type == HERE_DOC)
		new_file(token->token, &cmd->redir, HERE_DOC);
}

void	new_file(char *value, t_redir **head, t_type redir)
{
	t_redir	*node;
	t_redir	*tmp;

	tmp = *head;
	node = new_redir_node(value, redir);
	if (!node)
		return ;
	while (tmp && tmp->next)
		tmp = tmp->next;
	if (!tmp)
	{
		*head = node;
		return ;
	}
	tmp->next = node;
}

t_redir	*new_redir_node(char *value, t_type redir)
{
	t_redir	*node;

	node = ft_calloc(1, sizeof (t_redir));
	if (!node)
		return (NULL);
	node->redir = redir;
	node->value = value;
	return (node);
}
