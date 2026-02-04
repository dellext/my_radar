/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** main2.c
*/


#include <SFML/Graphics.h>
#include <SFML/System.h>

sfCircleShape *create_circle(sfVector2f p, float r);
int is_intersecting_circles(sfCircleShape *c1, sfCircleShape *c2);

int main(void)
{
    sfRenderWindow *w = sfRenderWindow_create((sfVideoMode){800,600,32}, "test", sfResize | sfClose, NULL);
    sfCircleShape *c1 = create_circle((sfVector2f){200,300}, 80);
    sfCircleShape *c2 = create_circle((sfVector2f){350,300}, 80);
    while (sfRenderWindow_isOpen(w)) {
        sfEvent e;
        while (sfRenderWindow_pollEvent(w, &e))
            if (e.type == sfEvtClosed)
                sfRenderWindow_close(w);
                sfCircleShape_setFillColor(c1, is_intersecting_circles(c1,c2) ? sfWhite : sfTransparent);
                sfCircleShape_setFillColor(c2, is_intersecting_circles(c1,c2) ? sfWhite : sfTransparent);
                sfRenderWindow_clear(w, sfBlack);
                sfRenderWindow_drawCircleShape(w, c1, NULL);
                sfRenderWindow_drawCircleShape(w, c2, NULL);
                sfRenderWindow_display(w);
    }
    return 0;
}
