#include "graph.h"

static int end_x = 30, end_y = 15;

static void bresenham(int x, int y, int x2, int y2)
{
    int dx = abs(x2 - x), dy = abs(y2 - y);
    int x_step = x < x2 ? 1 : -1, y_step = y < y2 ? 1 : -1;
    int error = dx - dy;

    for (;;) {
        plot(x, y, MINT);
        if (x == x2 && y == y2) break;

        /* The same error value decides both moves, including diagonals. */
        int twice = 2 * error;
        if (twice > -dy) {
            error -= dy;
            x += x_step;
        }
        if (twice < dx) {
            error += dx;
            y += y_step;
        }
    }
}

static void draw(void)
{
    line_graph("Bresenham's line drawing", -30, -14, end_x, end_y);
    bresenham(-30, -14, end_x, end_y);
}

static void key(int k)
{
    move_end(k, &end_x, &end_y);
    if (k == 'R') { end_x = 30; end_y = 15; }
}

int main(int argc, char **argv)
{
    return run(argc, argv, "02 - Bresenham line", draw, key, 0);
}
