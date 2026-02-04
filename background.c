/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** background.c
*/


#include "include/my_radar.h"

void init_background(radar_t *radar)
{
    sfVector2u size;

    radar->bg_texture = sfTexture_createFromFile(
        "assets/background.png", NULL);
    if (!radar->bg_texture)
        error_exit();
    radar->background = sfSprite_create();
    sfSprite_setTexture(radar->background,
        radar->bg_texture, sfTrue);
    size = sfTexture_getSize(radar->bg_texture);
    sfSprite_setScale(radar->background,
        (sfVector2f){
            1920.0f / size.x,
            1080.0f / size.y
    });
}
