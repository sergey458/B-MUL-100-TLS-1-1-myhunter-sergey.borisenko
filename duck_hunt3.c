/*
** EPITECH PROJECT, 2021
** DUCK HUNT 3
** File description:
** DUCK HUNT 3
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
