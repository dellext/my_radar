/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** collisions.c
*/

#include "include/my_radar.h"

static int in_zone(tower_t *t, plane_t *p)
{
    float dx = p->pos.x - t->pos.x;
    float dy = p->pos.y - t->pos.y;

    return (dx * dx + dy * dy <= t->radius * t->radius);
}

static int protected_plane(radar_t *radar, plane_t *p)
{
    tower_t *t = radar->towers;

    while (t) {
        if (in_zone(t, p))
            return 1;
        t = t->next;
    }
    return 0;
}

static int can_collide(radar_t *radar, plane_t *a, plane_t *b)
{
    if (a->dead || b->dead)
        return 0;
    if (!a->active || !b->active)
        return 0;
    if (!sfFloatRect_intersects(&a->hitbox, &b->hitbox, NULL))
        return 0;
    if (protected_plane(radar, a) && protected_plane(radar, b))
        return 0;
    return 1;
}

static void collision2(radar_t *radar, plane_t *a)
{
    plane_t *b = a->next;

    while (b) {
        if (can_collide(radar, a, b)) {
            a->dead = 1;
            b->dead = 1;
        }
        b = b->next;
    }
}

void handle_collisions(radar_t *radar)
{
    plane_t *a = radar->planes;

    while (a) {
        collision2(radar, a);
        a = a->next;
    }
}

int all_planes_done(radar_t *radar)
{
    plane_t *p = radar->planes;

    while (p) {
        if (!p->dead)
            return 0;
        p = p->next;
    }
    return 1;
}
