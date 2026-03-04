/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_firstchar.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <lle-cout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 15:19:52 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/03 01:22:35 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

/* Give len to first key or -1 */
int	ft_firstchar(char *str, char key)
{
	int	i;

	i = 0;
	while (str && str[i])
	{
		if (str[i] == key)
			return (i);
		i++;
	}
	return (-1);
}
