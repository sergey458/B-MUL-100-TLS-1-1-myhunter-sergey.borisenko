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
#include "include/my_hunter.h"

void destroy(sfRenderWindow *win, sfTexture *t, sfSprite *s)
{
    sfSprite_destroy(s);
    sfTexture_destroy(t);
    sfRenderWindow_destroy(win);
}

void *hltw_mover(int *hltw, int *xy)
{
    xy[0] = xy[0] + 30;
    hltw[1] = hltw[1] + 110;
    if (hltw[1] > 221) {
        hltw[0] = 110;
        hltw[1] = 0;
        hltw[2] = 0;
        hltw[3] = 110;
    }
    if (xy[0] > 800)
        xy[0] = -110;
        xy[1] = 120;
}

int duck_hunt(sfRenderWindow *win, sfTexture *t, sfSprite *s)
{
    int hltw[] = {110, -110, 0, 110};
    int exit = 0;
    sfVideoMode mode = {800, 600, 32};
    int xy[] = {-110, 120};

    win = sfRenderWindow_create(mode, "MY HUNTER", sfResize | sfClose, NULL);
    if (!win)
        exit = 84;
    t = sfTexture_createFromFile("sprites/duck.png", NULL);
    if (!t)
        exit = 84;
    s = sfSprite_create();
    sfSprite_setTexture(s, t, sfTrue);
    while (sfRenderWindow_isOpen(win)) {
        hltw_mover(hltw, xy);
        loop(win, s, hltw, xy);
    }
    destroy(win, t, s);
    return exit;
}

void description(void)
{
    my_putstr("MY HUNTER");
    my_putstr("\n");
    my_putstr("\n");
    my_putstr("Le but de ce jeu est de ne pas laiser le canard");
    my_putstr(" sortir de l'air de jeu.");
    my_putstr("\n");
    my_putstr("Pour cela clickez lui dessus afin de le renvoyer");
    my_putstr(" à sa ligne de départ.");
    my_putstr("\n");
    my_putstr("Le joueur qui a retenu la canard le plus longtemps");
    my_putstr(" a gagné !");
    my_putstr("\n");
}

int main(int argc, char *argv[])
{
    int succ = 0;
    sfRenderWindow *win;
    sfTexture *t;
    sfSprite *s;

    if (argc < 2)
        succ = duck_hunt(win, t, s);
    else
        if (argv[1][1] == 'h')
            description();
    return succ;
}
