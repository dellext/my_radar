/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** tower.c
*/


#include "include/my_radar.h"

static void init_zone(tower_t *t)
{
    t->zone = sfCircleShape_create();
    sfCircleShape_setRadius(t->zone, t->radius);
    sfCircleShape_setOrigin(t->zone,
        (sfVector2f){t->radius, t->radius});
    sfCircleShape_setFillColor(t->zone,
        (sfColor){0, 255, 100, 50});
}

static void center_sprite(sfSprite *sprite, sfTexture *tex)
{
    sfVector2u size = sfTexture_getSize(tex);

    sfSprite_setOrigin(sprite,
        (sfVector2f){
            size.x / 2.0f,
            size.y / 2.0f
    });
}

tower_t *create_tower(float x, float y, float radius)
{
    tower_t *t = malloc(sizeof(tower_t));
    sfTexture *tex = sfTexture_createFromFile(
        "assets/tower.png", NULL);

    if (!t || !tex)
        error_exit();
    t->pos = (sfVector2f){x, y};
    t->radius = radius;
    t->sprite = sfSprite_create();
    sfSprite_setTexture(t->sprite, tex, sfTrue);
    sfSprite_setScale(t->sprite,
        (sfVector2f){0.1f, 0.1f});
    center_sprite(t->sprite, tex);
    init_zone(t);
    sfSprite_setPosition(t->sprite, t->pos);
    sfCircleShape_setPosition(t->zone, t->pos);
    t->next = NULL;
    return t;
}

void draw_towers(radar_t *radar)
{
    tower_t *t = radar->towers;

    while (t) {
        if (radar->show_hitbox)
            sfRenderWindow_drawCircleShape(
                radar->window, t->zone, NULL);
        if (radar->show_sprite)
            sfRenderWindow_drawSprite(
                radar->window, t->sprite, NULL);
        t = t->next;
    }
}
