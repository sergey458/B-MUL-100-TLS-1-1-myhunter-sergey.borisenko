/*
** EPITECH PROJECT, 2021
** OPENING A WINDOW
** File description:
** OPENING A WINDOW
*/
#include <SFML/Graphics.h>

int main()
{
    sfVideoMode mode = {800, 600, 32};
    sfRenderWindow* win = NULL;
    sfEvent event;

    win = sfRenderWindow_create(mode, "window", sfResize | sfClose, NULL);
    if (!win)
        return 84;
    while (sfRenderWindow_isOpen(win)) {
        while (sfRenderWindow_pollEvent(win, &event)) {
            if (event.type == sfEvtClosed) {
                sfRenderWindow_close(win);
            }
        }
    }
    sfRenderWindow_destroy(win);
    return 0;
}
