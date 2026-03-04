/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 17:22:00 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 12:15:42 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	is_logic_tk(t_type type)
{
	return (type > 8 || (type > 1 && type < 5));
}

bool	is_cmd_arg_tk(t_type type)
{
	return (type < 2 && type >= 0);
}

bool	is_redir_tk(t_type type)
{
	return (type > 4 && type < 9);
}

bool	handle_ambiguous_redir(t_token **save)
{
	int		i;
	t_redir	*redir;

	i = 0;
	while (save && save [i])
	{
		if (save[i]->type == CMD)
		{
			redir = save[i]->cmd->redir;
			while (redir)
			{
				if (redir->value[0] == 0)
				{
					ft_printf(STDERR_FILENO, AMBREDIR, save[i]->cmd->exec_path);
					return (true);
				}
				redir = redir->next;
			}
		}
		i++;
	}
	return (false);
}

void	init_things(int *i, int *j, t_token **token)
{
	*j = 0;
	*i = 0;
	*token = NULL;
}
