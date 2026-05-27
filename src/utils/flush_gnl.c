/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flush_gnl.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/15 18:55:32 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/15 18:55:33 by csimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	flush_gnl(int fd)
{
    char	*temp;

    while (1)
    {
        temp = get_next_line(fd);
        if (!temp)
            break ;
        free(temp);
    }
    return (1);
}