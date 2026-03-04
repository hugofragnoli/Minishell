/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pre_parsing1.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 16:35:39 by hfragnol          #+#    #+#             */
/*   Updated: 2025/07/18 12:15:42 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	is_logic_operator(char c)
{
	if (c == '&' || c == '|' || c == '<' || c == '>')
		return (true);
	return (false);
}

bool	return_quotes_error(char *line)
{
	int	total_count;
	int	count_single;
	int	count_double;

	count_single = count_sing_quotes(line);
	count_double = count_double_quotes(line);
	total_count = count_total_quotes(line);
	if (total_count % 2 != 0 && total_count != 0)
	{
		if (count_single % 2 != 0)
		{
			ft_printf(STDERR_FILENO, "syntax error: unclosed single quote\n");
			return (false);
		}
		if (count_double % 2 != 0)
		{
			ft_printf(STDERR_FILENO, "syntax error: unclosed double quote\n");
			return (false);
		}
	}
	return (true);
}

// ne pas oublier de combiner les conditions avec les quotes.
bool	check_paren_valid(char *line)
{
	int			i;
	int			count;
	t_qtstate	state;

	init_qt_state(&state);
	init_i_and_j(&i, &count);
	while (line[++i])
	{
		update_quotes_state(&state, line[i]);
		if (!state.single_open && !state.double_open)
		{
			if (line[i] == '(')
				count++;
			if (line[i] == ')')
				count--;
			if (count < 0)
				return (ft_printf(STDERR_FILENO,
						"syntax error near unexpected token `)'\n"), false);
		}
	}
	if (count != 0)
		return (ft_printf(STDERR_FILENO,
				"syntax error near unexpected token `('\n"), false);
	return (true);
}

bool	check_valid_pipes(char *line)
{
	t_qtstate	state;
	int			i;
	int			j;

	init_i_and_j(&i, &j);
	init_qt_state(&state);
	while (line[++i])
	{
		update_quotes_state(&state, line[i]);
		if (!state.single_open && !state.double_open)
		{
			if (line[i] == '|')
			{
				j = i + 1;
				while (line[j] == ' ' || line[j] == '\t')
					j++;
				if (line[j] == '|' && j != i + 1)
					return (ft_printf(STDERR_FILENO,
							"syntax error near unexpected token `%c'\n",
							line[j]), false);
			}
		}
	}
	return (true);
}

bool	single_operators_last(char *line)
{
	t_qtstate	state;
	char		c;
	int			i;

	i = -1;
	init_qt_state(&state);
	while (line[++i])
	{
		update_quotes_state(&state, line[i]);
		if (state.single_open == false && state.double_open == false)
		{
			if ((line[i] == '&' || line[i] == '|') && (line[i + 1] != line[i]))
			{
				c = line[i];
				i++;
				while (line[i] == ' ' || line[i] == '\t')
					i++;
				if (line[i] == '\0' || line[i] == '\n' || line[i] == ')')
					return (ft_printf(STDERR_FILENO,
							"syntax error near unexpected token '%c'\n", c),
						true);
			}
		}
	}
	return (false);
}
