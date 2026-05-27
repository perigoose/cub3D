/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_back_with_zeros.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 22:59:52 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/18 22:59:53 by csimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

char **fill_back_with_zeros(char **map, int *pos, char player_direction)
{
    int i;
    int y;

    i = 0;
    y = 0;
    while (map[i])
    {
        while (map[i][y])
        {
            if (map[i][y] == 'X')
                map[i][y] = '0';
            y++;
        }
        y = 0;
        i++;
    }
    map[pos[0]][pos[1]] = player_direction;
    return (map);
}