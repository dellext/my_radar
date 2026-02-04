/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** plane.c
*/

#include "include/my_radar.h"
#include <math.h>

#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif

static sfVector2f compute_dir(
    const sfVector2f *start,
    const sfVector2f *end)
{
    sfVector2f d = {
        end->x - start->x,
        end->y - start->y
    };
    float len = sqrt(d.x * d.x + d.y * d.y);

    if (len == 0)
        return (sfVector2f){0, 0};
    d.x /= len;
    d.y /= len;
    return d;
}

static float dir_to_angle(const sfVector2f *dir)
{
    return atan2(dir->y, dir->x) * 180.0f / M_PI;
}

static void init_sprite(plane_t *p)
{
    sfTexture *tex = sfTexture_createFromFile(
        "assets/plane.png", NULL);
    sfVector2u size;

    if (!tex)
        error_exit();
    p->sprite = sfSprite_create();
    sfSprite_setTexture(p->sprite, tex, sfTrue);
    sfSprite_setScale(p->sprite,
        (sfVector2f){0.25f, 0.25f});
    size = sfTexture_getSize(tex);
    sfSprite_setOrigin(p->sprite,
        (sfVector2f){
            size.x / 2.0f,
            size.y / 2.0f
    });
}

static void init_hitbox(plane_t *p)
{
    p->box = sfRectangleShape_create();
    sfRectangleShape_setSize(p->box,
        (sfVector2f){20, 20});
    sfRectangleShape_setOrigin(p->box,
        (sfVector2f){10, 10});
    sfRectangleShape_setFillColor(p->box,
        (sfColor){0, 0, 0, 0});
    sfRectangleShape_setOutlineThickness(p->box, 1);
    sfRectangleShape_setOutlineColor(p->box, sfRed);
}

plane_t *create_plane(plane_info_t *info)
{
    plane_t *p = malloc(sizeof(plane_t));

    if (!p)
        error_exit();
    p->pos = info->start;
    p->hitbox = (sfFloatRect){ p->pos.x - 10.0f,
        p->pos.y - 10.0f, 20.0f, 20.0f };
    p->dest = info->end;
    p->dir = compute_dir(&info->start, &info->end);
    p->speed = info->speed;
    p->delay = info->delay;
    p->active = 0;
    p->dead = 0;
    p->next = NULL;
    init_sprite(p);
    init_hitbox(p);
    sfSprite_setRotation(p->sprite, dir_to_angle(&p->dir));
    return p;
}

static void move_plane(plane_t *p, float dt)
{
    p->pos.x += p->dir.x * p->speed * dt;
    p->pos.y += p->dir.y * p->speed * dt;
    sfSprite_setPosition(p->sprite, p->pos);
    sfRectangleShape_setPosition(p->box, p->pos);
    p->hitbox = (sfFloatRect){
        p->pos.x - 10,
        p->pos.y - 10,
        20,
        20
    };
}

void update_planes(radar_t *radar, float dt)
{
    plane_t *p = radar->planes;

    while (p) {
        if (!p->active && !p->dead
            && radar->sim_time >= p->delay)
            p->active = 1;
        if (p->active && !p->dead)
            move_plane(p, dt);
        p = p->next;
    }
}

void draw_planes(radar_t *radar)
{
    plane_t *p = radar->planes;

    while (p) {
        if (!p->active || p->dead) {
            p = p->next;
            continue;
        }
        if (radar->show_sprite)
            sfRenderWindow_drawSprite(
                radar->window, p->sprite, NULL);
        if (radar->show_hitbox)
            sfRenderWindow_drawRectangleShape(
                radar->window, p->box, NULL);
        p = p->next;
    }
}
