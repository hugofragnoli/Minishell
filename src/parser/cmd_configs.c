/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_configs.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 15:29:39 by lle-cout          #+#    #+#             */
/*   Updated: 2025/06/18 16:54:42 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	new_cmd_config(t_token **head, t_token *start, t_token *end)
{
	t_cmd	*cmd;
	t_token	*tmp;

	cmd = ft_calloc(1, sizeof (t_cmd));
	cmd->exec_args = malloc_cmd_args(start, end);
	while (start && start != end)
	{
		tmp = start;
		if (is_redir_tk(start->type))
			add_redirection(start, cmd);
		else if (is_cmd_arg_tk(start->type))
			add_cmd_config(start, cmd);
		start = start->next;
		consume_token(head, tmp);
		tmp = start;
	}
}

char	**malloc_cmd_args(t_token *start, t_token *end)
{
	size_t	count;
	char	**ptr_array;

	count = 0;
	ptr_array = NULL;
	while (start && start != end)
	{
		if (start->type == ARGS || start->type == CMD)
			count++;
		start = start->next;
	}
	ptr_array = ft_calloc(count + 1, sizeof (char *));
	return (ptr_array);
}

void	add_cmd_config(t_token *token, t_cmd *cmd)
{
	int	i;

	i = 0;
	if (token->type == CMD)
	{
		token->cmd = cmd;
		cmd->exec_path = ft_strdup(token->token);
		cmd->exec_args[0] = token->token;
	}
	else
	{
		while (cmd->exec_args[i])
			i++;
		cmd->exec_args[i] = token->token;
	}
}
