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

int chrono(sfRenderWindow *win, sfSprite *sprite, sfIntRect rect)
{
    int off = 0;
    float seconds;
    sfClock *clock;
    sfTime time;

    clock = sfClock_create();
    while (off != 1) {
        sfRenderWindow_clear(win, sfBlack);
        sfSprite_setTextureRect(sprite, rect);
        sfRenderWindow_drawSprite(win, sprite, NULL);
        sfRenderWindow_display(win);
        time = sfClock_getElapsedTime(clock);
        seconds = time.microseconds / 1000000.0;
        if (seconds > 1.0) {
            my_putstr("One more second elapsed...");
            sfClock_restart(clock);
            off = 1;
            sfClock_destroy(clock);
        }
    }
    return off;
}

void loop(sfRenderWindow *win, sfSprite *sprite, sfEvent event)
{
    int off = 0;
    sfIntRect rect;

    rect.height = 110;
    rect.left = 110;
    rect.top = 0;
    rect.width = 110;
    while (sfRenderWindow_pollEvent(win, &event)) {
        if (event.type == sfEvtClosed) {
            sfRenderWindow_close(win);
            off = 1;
        }
    }
    off = chrono(win, sprite, rect);
}

int duck_hunt(sfRenderWindow *win, sfTexture *texture, sfSprite *sprite)
{
    int EXIT_SUCCESS = 0;
    int EXIT_FAILURE = 84;
    sfVideoMode mode = {800, 600, 32};
    sfEvent event;

    win = sfRenderWindow_create(mode, "MY HUNTER", sfResize | sfClose, NULL);
    if (!win)
        return EXIT_FAILURE;
    texture = sfTexture_createFromFile("sprites/duck.png", NULL);
    if (!texture)
        return EXIT_FAILURE;
    sprite = sfSprite_create();
    sfSprite_setTexture(sprite, texture, sfTrue);
    while (sfRenderWindow_isOpen(win)) {
        loop(win, sprite, event);
    }
    sfSprite_destroy(sprite);
    sfTexture_destroy(texture);
    sfRenderWindow_destroy(win);
    return EXIT_SUCCESS;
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
