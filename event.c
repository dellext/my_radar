/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** event.c
*/


#include "include/my_radar.h"

static void handle_key(sfEvent event, radar_t *radar)
{
    if (event.key.code == sfKeyL)
        radar->show_hitbox = !radar->show_hitbox;
    if (event.key.code == sfKeyS)
        radar->show_sprite = !radar->show_sprite;
}

void handle_events(radar_t *radar)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(radar->window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(radar->window);
        if (event.type == sfEvtKeyPressed)
            handle_key(event, radar);
    }
}
