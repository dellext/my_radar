/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** drawing_circle.c
*/


#include <SFML/Graphics.h>

sfCircleShape *create_circle(sfVector2f position, float radius)
{
    sfCircleShape *circle;
    sfColor transparent = sfColor_fromRGBA(0, 0, 0, 0);
    sfColor white = sfWhite;

    circle = sfCircleShape_create();
    if (!circle)
        return NULL;
    sfCircleShape_setRadius(circle, radius);
    sfCircleShape_setFillColor(circle, transparent);
    sfCircleShape_setOutlineColor(circle, white);
    sfCircleShape_setOutlineThickness(circle, 1.0f);
    sfCircleShape_setPosition(circle, position);
    return circle;
}
