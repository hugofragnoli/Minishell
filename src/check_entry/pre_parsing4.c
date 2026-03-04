/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pre_parsing4.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/08 16:32:04 by hfragnol          #+#    #+#             */
/*   Updated: 2025/07/18 12:15:42 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	handle_triple_infile(char *line)
{
	int			i;
	t_qtstate	state;

	init_qt_state(&state);
	i = 0;
	while (line[i])
	{
		update_quotes_state(&state, line[i]);
		if (!state.single_open && !state.double_open)
		{
			if (line[i] == '>' && line[i + 1] == '>' && line[i + 2] == '>')
				return (ft_printf(STDERR_FILENO,
						"syntax error near unexpected token `>\'\n"), true);
		}
		i++;
	}
	return (false);
}

bool	double_operators_last(char *line)
{
	t_qtstate	state;
	int			i;
	int			j;

	init_i_and_j(&i, &j);
	init_qt_state(&state);
	while (line[++i])
	{
		update_quotes_state(&state, line[i]);
		if (state.single_open == false && state.double_open == false)
		{
			if ((line[i] == '&' || line[i] == '|') && (line[i + 1] == line[i]))
			{
				j = i + 1;
				while (line[j] == ' ' || line[j] == '\t')
					j++;
				if (line[j] == '\0' || line[j] == '\n')
					return (ft_printf(STDERR_FILENO,
							"syntax error near unexpected token "
							"'%c%c'\n", line[i], line[i + 1]), true);
			}
		}
	}
	return (false);
}

bool	handle_redir_chelou(char *line)
{
	int			i;
	t_qtstate	state;

	i = 0;
	init_qt_state(&state);
	while (line[i])
	{
		update_quotes_state(&state, line[i]);
		if (!state.single_open && !state.double_open)
		{
			if ((line[i] == '<' && line[i + 1] == '<' && line[i + 2] == '<')
				|| (line[i] == '<' && line[i + 1] == '>') || ((line[i] == '>'
						|| line[i] == '<') && line[i + 1] == '|')
				|| (line[i] == '|' && (line[i + 1] == '<' || line[i
							+ 1] == '>'))
				|| (line[i] == '>' && line[i + 1] == '<'))
			{
				return (ft_printf(STDERR_FILENO,
						"syntax error near unexpected token `%c'\n", line[i]),
					true);
			}
		}
		i++;
	}
	return (false);
}

bool	handle_parenthesis_complex(char *line)
{
	t_qtstate	state;
	int			i;

	i = -1;
	init_qt_state(&state);
	while (line[++i])
	{
		if (!state.single_open && !state.double_open)
		{
			update_quotes_state(&state, line[i]);
			if (line[i] == '(')
			{
				i++;
				while (line[i] == ' ' || line[i] == '\t')
					i++;
				if ((line[i] == '&' || line[i] == '|' || line[i] == ')')
					&& (line[i + 1] != line[i]))
					return (ft_printf(STDERR_FILENO,
							"syntax error near unexpected token `('\n"), true);
			}
		}
	}
	return (false);
}
