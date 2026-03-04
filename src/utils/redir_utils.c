/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hugofragnoli <hugofragnoli@student.42.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 13:12:11 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/11 11:44:50 by hugofragnol      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	open_infile(char *file, t_type type)
{
	int	fd;

	fd = 0;
	if (type == INFILE)
		fd = open(file, O_RDONLY);
	else if (type == HERE_DOC)
		fd = open(file, O_RDONLY);
	return (fd);
}

int	open_outfile(char *file, t_type type)
{
	int	fd;

	fd = 0;
	if (type == OUTFILE)
		fd = open(file, O_CREAT | O_RDWR | O_TRUNC, 0644);
	else if (type == APPEND)
		fd = open(file, O_CREAT | O_RDWR | O_APPEND, 0644);
	return (fd);
}
