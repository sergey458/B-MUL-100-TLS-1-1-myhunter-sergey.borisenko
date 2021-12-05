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

void plans(sfRenderWindow *win, sfSprite *s, sfIntRect r, sfVector2f p)
{
    sfRenderWindow_clear(win, sfBlack);
    sfSprite_setTextureRect(s, r);
    sfSprite_setPosition(s, p);
}

void drade(sfRenderWindow *win, sfSprite *s, sfSprite *s2, sfTexture *t2)
{
    t2 = sfTexture_createFromFile("sprites/background_field.jpg", NULL);
    s2 = sfSprite_create();
    sfSprite_setTexture(s2, t2, sfTrue);
    sfRenderWindow_drawSprite(win, s2, NULL);
    sfRenderWindow_drawSprite(win, s, NULL);
    sfRenderWindow_display(win);
    sfSprite_destroy(s2);
    sfTexture_destroy(t2);
}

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
