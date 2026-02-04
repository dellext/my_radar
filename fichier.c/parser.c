/*
** EPITECH PROJECT, 2025
** piscine
** File description:
** parser.c
*/

#include "include/my_radar.h"

static void add_plane(radar_t *radar, plane_t *p)
{
    p->next = radar->planes;
    radar->planes = p;
}

static void add_tower(radar_t *radar, tower_t *t)
{
    t->next = radar->towers;
    radar->towers = t;
}

static int parse_plane(char *line, radar_t *radar)
{
    plane_info_t info;

    if (sscanf(line, "A %f %f %f %f %f %f",
            &info.start.x, &info.start.y,
            &info.end.x, &info.end.y,
            &info.speed, &info.delay) != 6)
        return 84;
    add_plane(radar, create_plane(&info));
    return 0;
}

static int parse_tower(char *line, radar_t *radar)
{
    float x;
    float y;
    float r;

    if (sscanf(line, "T %f %f %f", &x, &y, &r) != 3)
        return 84;
    add_tower(radar, create_tower(x, y, r));
    return 0;
}

int parse_file(char *path, radar_t *radar)
{
    FILE *f = fopen(path, "r");
    char *line = NULL;
    size_t len = 0;

    if (!f)
        return 84;
    while (getline(&line, &len, f) != -1) {
        if (line[0] == 'A' && parse_plane(line, radar))
            return 84;
        if (line[0] == 'T' && parse_tower(line, radar))
            return 84;
    }
    free(line);
    fclose(f);
    return 0;
}
