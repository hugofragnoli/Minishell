/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enum.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hugofragnoli <hugofragnoli@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 17:22:19 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/03 16:48:17 by hugofragnol      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENUM_H
# define ENUM_H

typedef enum e_type
{
	CMD,
	ARGS,
	PIPE,
	AND,
	OR,
	INFILE,
	HERE_DOC,
	OUTFILE,
	APPEND,
	P_OPEN,
	P_CLOSE,
}	t_type;

typedef enum e_qtstatus
{
	QUOTE_OK,
	QUOTE_ERROR,
	QUOTE_UNCLOSED,
}	t_qtstatus;

typedef enum e_nodetype
{
	NODE_CMD = 1,
	NODE_PIPE = 2,
	NODE_AND = 3,
	NODE_OR = 4,
	NODE_SUBSHELL = 5,
}	t_nodetype;

typedef enum e_priority
{
	PRIO_AND_OR = 2,
	PRIO_PIPE = 1
}	t_priority;

#endif
