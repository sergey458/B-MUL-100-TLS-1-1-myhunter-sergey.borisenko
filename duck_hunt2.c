/*
** EPITECH PROJECT, 2021
** DUCK HUNT 2
** File description:
** DUCK HUNT 2
*/
#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include <SFML/Graphics/Export.h>
#include <SFML/Window.h>
#include <SFML/System.h>
#include <stdio.h>
#include "include/my.h"
#include "include/my_hunter.h"

void superpo(sfRenderWindow *win, sfSprite *s, int *hltw, int *xy)
{
    sfIntRect r;
    sfVector2f p;
    sfSprite *s2;
    sfTexture *t2;

    r.height = hltw[0];
    r.left = hltw[1];
    r.top = hltw[2];
    r.width = hltw[3];
    p.x = xy[0];
    p.y = xy[1];
    plans(win, s, r, p);
    drade(win, s, s2, t2);
}

void chrono(sfRenderWindow *win, sfSprite *s, int *hltw, int *xy)
{
    int off = 0;
    float seconds;
    sfClock *clock;
    sfTime time;

    clock = sfClock_create();
    while (off != 1) {
        time = sfClock_getElapsedTime(clock);
        seconds = time.microseconds / 1000000.0;
        if (seconds > 0.20) {
            superpo(win, s, hltw, xy);
            sfClock_restart(clock);
            sfClock_destroy(clock);
            off = 1;
        }
    }
}

void shoot(sfVector2i cl, int *xy)
{
    if (cl.x >= xy[0] - 40 && cl.y >= xy[1]) {
        if (cl.x <= xy[0] + 110 && cl.y <= xy[1] + 110) {
            xy[0] = -110;
            xy[1] = 0;
        }
    }
}

void loop(sfRenderWindow *win, sfSprite *s, int *hltw, int *xy)
{
    sfEvent event;
    sfVector2i cl;

    while (sfRenderWindow_pollEvent(win, &event)) {
        if (event.type == sfEvtClosed) {
            sfRenderWindow_close(win);
        }
        if (event.type == sfEvtMouseButtonPressed) {
            cl = sfMouse_getPositionRenderWindow(win);
            shoot(cl, xy);
        }
    }
    chrono(win, s, hltw, xy);
}
