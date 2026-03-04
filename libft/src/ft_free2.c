/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_free2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 16:20:27 by lle-cout          #+#    #+#             */
/*   Updated: 2025/05/07 01:12:14 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

/* Free NULL terminated ptr array and set **ptr to NULL
Call by reference: (void ***)&ptr**/
void	ft_free2(void ***ptr)
{
	int	i;

	i = 0;
	if (ptr && *ptr)
	{
		while ((*ptr)[i])
		{
			free((*ptr)[i]);
			(*ptr)[i] = NULL;
			i++;
		}
		free(*ptr);
		*ptr = NULL;
	}
}
