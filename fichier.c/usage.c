/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** usage
*/

#include "include/my_radar.h"

void display_usage(void)
{
    write(1, "USAGE\n", 6);
    write(1, " ./my_radar [file]\n\n", 21);
    write(1, "KEYS\n", 5);
    write(1, " L : toggle hitboxes & zones\n", 29);
    write(1, " S : toggle sprites\n", 20);
}
