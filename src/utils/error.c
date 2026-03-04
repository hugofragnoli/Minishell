/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 18:17:35 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 16:44:51 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	init_error(t_shell *sh, char *error)
{
	if (error)
		perror(error);
	ft_free2((void ***)&sh->env);
	ft_free2((void ***)&sh->path);
	ft_lstclear(&sh->tokens);
	exit(EXIT_FAILURE);
}

bool	is_subshell(t_token *tokens)
{
	while (tokens)
	{
		if (tokens->type == P_OPEN)
			return (true);
		tokens = tokens->next;
	}
	return (false);
}
