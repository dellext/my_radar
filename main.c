/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** main.c
*/

#include "include/my_radar.h"

static void init_radar(radar_t *radar)
{
    sfVideoMode mode = {1920, 1080, 32};

    radar->window = sfRenderWindow_create(
        mode, "my_radar", sfResize | sfClose, NULL);
    radar->clock = sfClock_create();
    radar->sim_time = 0;
    radar->planes = NULL;
    radar->towers = NULL;
    radar->show_hitbox = 1;
    radar->show_sprite = 1;
    if (!radar->window || !radar->clock)
        error_exit();
    init_background(radar);
}

int main(int ac, char **av)
{
    radar_t radar;

    if (ac == 2 && av[1][0] == '-' && av[1][1] == 'h') {
        display_usage();
        return 0;
    }
    if (ac != 2)
        error_exit();
    init_radar(&radar);
    if (parse_file(av[1], &radar))
        error_exit();
    radar_loop(&radar);
    return 0;
}
