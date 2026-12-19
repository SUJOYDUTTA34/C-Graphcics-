#include "canvas.h"

static void eye(int x, int y)
{
    oval(x, y, 38, 47, PAPER);
    oval(x, y+3, 22, 31, INK);
    disk(x+7, y-10, 8, PAPER);
}

static void draw(void)
{
    clear_canvas(RGB(53, 64, 125));
    disk(450, 313, 238, RGB(39, 47, 96));
    disk(450, 300, 238, INK);
    disk(450, 300, 230, GOLD);
    disk(450, 286, 216, RGB(255, 218, 82));

    eye(368, 258);
    eye(532, 258);
    oval(311, 335, 37, 20, RGB(255, 148, 96));
    oval(589, 335, 37, 20, RGB(255, 148, 96));

    POINT nose[] = {{451, 284}, {432, 326}, {464, 326}};
    stroke(nose, 3, 7, RGB(196, 115, 38));

    /* Trace a smile along the lower half of an ellipse. */
    for (int degrees = 12; degrees <= 168; ++degrees) {
        double t = degrees * PI / 180.0;
        int x = 450 + (int)round(105*cos(t));
        int y = 351 + (int)round(71*sin(t));
        disk(x, y, 6, INK);
    }
}

int main(int argc, char **argv)
{
    return run(argc, argv, "06 - Smiling face", draw, NULL, 0);
}
