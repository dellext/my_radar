/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** my_radar.h
*/

#ifndef MY_RADAR_H
    #define MY_RADAR_H

    #include <SFML/Graphics.h>
    #include <SFML/System.h>
    #include <SFML/Window.h>
    #include <unistd.h>
    #include <stdlib.h>
    #include <math.h>
    #include <stdio.h>

    #define PLANE_SIZE 20

typedef struct plane_s {
    sfVector2f pos;
    sfVector2f dest;
    sfVector2f dir;
    float speed;
    float delay;
    int active;
    int dead;
    sfSprite *sprite;
    sfRectangleShape *box;
    sfFloatRect hitbox;
    struct plane_s *next;
} plane_t;

typedef struct tower_s {
    sfVector2f pos;
    float radius;
    sfSprite *sprite;
    sfCircleShape *zone;
    struct tower_s *next;
} tower_t;

typedef struct radar_s {
    sfRenderWindow *window;
    sfClock *clock;
    float sim_time;
    int show_hitbox;
    int show_sprite;
    sfSprite *background;
    sfTexture *bg_texture;
    plane_t *planes;
    tower_t *towers;
} radar_t;

typedef struct plane_info_s {
    sfVector2f start;
    sfVector2f end;
    float speed;
    float delay;
} plane_info_t;

/* core */
int radar_loop(radar_t *radar);

/* init */
void init_background(radar_t *radar);

/* parser */
int parse_file(char *path, radar_t *radar);

/* plane */
plane_t *create_plane(plane_info_t *info);
void update_planes(radar_t *radar, float dt);
void draw_planes(radar_t *radar);

/* tower */
tower_t *create_tower(float x, float y, float radius);
void draw_towers(radar_t *radar);

/* collisions */
void handle_collisions(radar_t *radar);
int all_planes_done(radar_t *radar);

/* events */
void handle_events(radar_t *radar);

/* usage */
void display_usage(void);

/* utils */
int error_exit(void);

#endif
