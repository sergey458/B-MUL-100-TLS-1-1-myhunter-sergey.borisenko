/*
** EPITECH PROJECT, 2021
** DUCK HUNT
** File description:
** DUCK HUNT
*/
#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include <SFML/Graphics/Export.h>
#include <SFML/Window.h>
#include <SFML/System.h>
#include <stdio.h>
#include "include/my.h"

void superposition(sfRenderWindow *win, sfSprite *sprite, int *hltw)
{
    sfIntRect r;
    r.height = hltw[0];
    r.left = hltw[1];
    r.top = hltw[2];
    r.width = hltw[3];

    sfRenderWindow_clear(win, sfBlack);
    sfSprite_setTextureRect(sprite, r);
    sfRenderWindow_drawSprite(win, sprite, NULL);
    sfRenderWindow_display(win);
}

void chrono(sfRenderWindow *win, sfSprite *sprite, int *hltw)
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
            superposition(win, sprite, hltw);
            my_putstr("One more second elapsed...");
            my_put_nbr(hltw[0]);
            my_putstr("/");
            my_put_nbr(hltw[1]);
            my_putstr("/");
            my_put_nbr(hltw[2]);
            my_putstr("/");
            my_put_nbr(hltw[3]);
            my_putstr("/");
            sfClock_restart(clock);
            sfClock_destroy(clock);
            off = 1;
        }
    }
}

void loop(sfRenderWindow *win, sfSprite *sprite, sfEvent event, int *hltw)
{
    while (sfRenderWindow_pollEvent(win, &event)) {
        if (event.type == sfEvtClosed) {
            sfRenderWindow_close(win);
        }
    }
    chrono(win, sprite, hltw);
}

void destroy(sfRenderWindow *win, sfTexture *texture, sfSprite *sprite)
{
    sfSprite_destroy(sprite);
    sfTexture_destroy(texture);
    sfRenderWindow_destroy(win);
}

int *hltw_mover(int *hltw)
{
    hltw[1] = hltw[1] + 110;
    if (hltw[1] > 221) {
        hltw[0] = 110;
        hltw[1] = 0;
        hltw[2] = 0;
        hltw[3] = 110;
    }
    return hltw;
}

int duck_hunt(sfRenderWindow *win, sfTexture *texture, sfSprite *sprite)
{
    int hltw[] = {110, -110, 0, 110};
    int exit = 0;
    sfVideoMode mode = {800, 600, 32};
    sfEvent event;

    win = sfRenderWindow_create(mode, "MY HUNTER", sfResize | sfClose, NULL);
    if (!win)
        exit = 84;
    texture = sfTexture_createFromFile("sprites/duck.png", NULL);
    if (!texture)
        exit = 84;
    sprite = sfSprite_create();
    sfSprite_setTexture(sprite, texture, sfTrue);
    while (sfRenderWindow_isOpen(win)) {
        hltw_mover(hltw);
        loop(win, sprite, event, hltw);
    }
    destroy(win, texture, sprite);
    return exit;
}

int main(void)
{
    int succ = 0;
    sfRenderWindow *win;
    sfTexture *texture;
    sfSprite *sprite;

    succ = duck_hunt(win, texture, sprite);
    return succ;
}
