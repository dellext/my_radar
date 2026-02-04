/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** main.c
*/


#include <SFML/Graphics.h>

sfCircleShape *create_circle(sfVector2f position, float radius);

int main(void)
{
    sfRenderWindow *w = sfRenderWindow_create((sfVideoMode){800, 600, 32}, "Test", 0, NULL);
    sfCircleShape *c1 = create_circle((sfVector2f){200, 300}, 80);
    sfCircleShape *c2 = create_circle((sfVector2f){200, 450}, 80);
    while (sfRenderWindow_isOpen(w)) {
        sfEvent e;
        while (sfRenderWindow_pollEvent(w, &e))
            if (e.type == sfEvtClosed)
            sfRenderWindow_close(w);
            sfRenderWindow_clear(w, sfBlack);
            sfRenderWindow_drawCircleShape(w, c1, NULL);
            sfRenderWindow_drawCircleShape(w, c2, NULL);
            sfRenderWindow_display(w);
    }
    return 0;
}
