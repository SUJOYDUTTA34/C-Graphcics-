#include "canvas.h"

static void window_at(int x, int y)
{
    box(x-6, y-6, x+76, y+86, PAPER);
    box(x, y, x+70, y+80, RGB(68, 139, 171));
    line(x+35, y, x+35, y+80, 5, PAPER);
    line(x, y+40, x+70, y+40, 5, PAPER);
    box(x-11, y+86, x+81, y+94, RGB(156, 80, 56));
}

static void tree(int x, int y)
{
    box(x-11, y, x+11, y+140, RGB(120, 76, 51));
    oval(x, y, 65, 100, RGB(30, 126, 92));
    oval(x-16, y-14, 47, 83, RGB(57, 163, 101));
}

static void draw(void)
{
    clear_canvas(RGB(157, 221, 245));
    disk(742, 107, 58, RGB(255, 221, 98));
    oval(121, 130, 82, 24, PAPER);
    disk(103, 107, 32, PAPER);
    disk(147, 118, 26, PAPER);

    oval(170, 494, 440, 145, RGB(134, 198, 110));
    oval(780, 500, 430, 169, RGB(103, 186, 111));
    box(0, 445, WIDTH, HEIGHT, RGB(75, 168, 108));
    tree(132, 321);
    tree(775, 312);
    POINT path[] = {{406, 470}, {494, 470}, {572, 600}, {328, 600}};
    polygon(path, 4, RGB(232, 201, 150));

    /* Walls, chimney and triangular roof. */
    box(245, 258, 655, 475, RGB(255, 221, 154));
    box(556, 121, 605, 232, RGB(164, 67, 50));
    box(550, 111, 611, 129, RGB(120, 55, 48));
    POINT roof[] = {{195, 267}, {450, 70}, {705, 267}};
    polygon(roof, 3, RGB(217, 72, 52));
    line(195, 267, 705, 267, 12, RGB(136, 56, 49));
    disk(450, 191, 36, PAPER);
    disk(450, 191, 28, RGB(58, 112, 148));
    line(422, 191, 478, 191, 5, PAPER);
    line(450, 163, 450, 219, 5, PAPER);

    window_at(290, 320);
    window_at(540, 320);
    box(400, 307, 500, 475, PAPER);
    box(408, 315, 492, 475, RGB(116, 69, 57));
    disk(475, 401, 6, GOLD);
    box(389, 475, 511, 486, RGB(170, 135, 110));
}

int main(int argc, char **argv)
{
    return run(argc, argv, "05 - House", draw, NULL, 0);
}
