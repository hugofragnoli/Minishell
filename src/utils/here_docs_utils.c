/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_docs_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 13:08:30 by hfragnol          #+#    #+#             */
/*   Updated: 2025/07/18 10:31:59 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	write_lines_in_here_doc(char *cur_line, int fd)
{
	ft_putstr_fd(cur_line, fd);
	ft_putchar_fd('\n', fd);
}

/* give a random filename for file to /tmp/ */
void	get_random_filename(char *file_name)
{
	size_t			i;
	char			*charset;
	unsigned char	buffer[44];
	int				fd;

	i = 5;
	charset = "abcdefghijklmnopqrstuvwxyz0123456789";
	ft_strlcpy(file_name, "/tmp/", 6);
	fd = open("/dev/urandom", O_RDONLY);
	if (fd == -1)
		return ;
	if (read(fd, buffer, 44) < 0)
	{
		close(fd);
		return ;
	}
	while (i < 44)
	{
		file_name[i] = charset[buffer[i] % 36];
		i++;
	}
	file_name[i] = 0;
	close(fd);
}
