/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_entry.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 16:35:46 by hfragnol          #+#    #+#             */
/*   Updated: 2025/06/23 23:42:18 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	check_entry(char *line)
{
	if (return_quotes_error(line) == false || invalids_operators(line) == true
		|| check_paren_valid(line) == false
		|| handle_triple_infile(line) == true)
		return (false);
	else if (redir_then_nothing(line) == true || too_much_redir(line) == true
		|| operators_in_first(line) == true || operator_in_first(line) == true)
		return (false);
	else if (!line || logic_operator_at_end(line) == true)
		return (false);
	else if (and_or_last(line) == true
		|| handle_parenthesis_complex(line) == true)
		return (false);
	else if (error_operators_double(line) == true)
		return (false);
	else if (double_operators_last(line) == true
		|| triple_operator_last(line) == true)
		return (false);
	else if (single_operators_last(line) == true)
		return (false);
	else if (operator_follow_redir(line) == true)
		return (false);
	else if (check_valid_pipes(line) == false
		|| handle_redir_chelou(line) == true)
		return (false);
	return (true);
}

void	init_i_and_j(int *i, int *j)
{
	*j = 0;
	*i = -1;
}
