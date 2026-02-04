/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** radar_loop.c
*/


#include "include/my_radar.h"

int radar_loop(radar_t *radar)
{
    float dt;

    while (sfRenderWindow_isOpen(radar->window)) {
        handle_events(radar);
        dt = sfTime_asSeconds(
            sfClock_restart(radar->clock));
        radar->sim_time += dt;
        update_planes(radar, dt);
        handle_collisions(radar);
        if (all_planes_done(radar))
            sfRenderWindow_close(radar->window);
        sfRenderWindow_clear(radar->window, sfBlack);
        sfRenderWindow_drawSprite(
            radar->window, radar->background, NULL);
        draw_towers(radar);
        draw_planes(radar);
        sfRenderWindow_display(radar->window);
    }
    return 0;
}
