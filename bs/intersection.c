/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** intersection.c
*/


#include <SFML/Graphics.h>

int is_intersecting_circles(sfCircleShape *c1, sfCircleShape *c2)
{
    sfVector2f p1;
    sfVector2f p2;
    float r1;
    float r2;
    float dx;
    float dy;
    float dist_sq;
    float rad_sum;

    p1 = sfCircleShape_getPosition(c1);
    p2 = sfCircleShape_getPosition(c2);
    r1 = sfCircleShape_getRadius(c1);
    r2 = sfCircleShape_getRadius(c2);
    dx = (p1.x + r1) - (p2.x + r2);
    dy = (p1.y + r1) - (p2.y + r2);
    dist_sq = dx * dx + dy * dy;
    rad_sum = (r1 + r2) * (r1 + r2);
    if (dist_sq <= rad_sum)
        return 1;
    return 0;
}
