#include "graph.h"

static int end_x = 30, end_y = 15;

static void dda(int x1, int y1, int x2, int y2)
{
    int dx = x2 - x1, dy = y2 - y1;
    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    if (steps == 0) {
        plot(x1, y1, MINT);
        return;
    }

    /* Advance one pixel along the longer axis in each step. */
    double x_step = (double)dx / steps, y_step = (double)dy / steps;
    double x = x1, y = y1;
    for (int i = 0; i <= steps; ++i) {
        plot((int)round(x), (int)round(y), MINT);
        x += x_step;
        y += y_step;
    }
}
static void draw(void)
{
    line_graph("DDA line drawing", -30, -14, end_x, end_y);
    dda(-30, -14, end_x, end_y);
}

static void key(int k)
{
    move_end(k, &end_x, &end_y);
    if (k == 'R') { end_x = 30; end_y = 15; }
}

int main(int argc, char **argv)
{
    return run(argc, argv, "01 - DDA line", draw, key, 0);
}