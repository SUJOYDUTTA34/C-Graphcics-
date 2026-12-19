#include "graph.h"

static int radius = 18;

static void bresenham_circle(int cx, int cy, int r)
{
    int x = 0, y = r, d = 3 - 2*r;
    while (x <= y) {
        plot_eight(cx, cy, x, y);
        /* Update Bresenham's integer decision variable. */
        if (d < 0) {
            d += 4*x + 6;
        } else {
            d += 4*(x-y) + 10;
            --y;
        }
        ++x;
    }
}

static void draw(void)
{
    circle_graph("Bresenham's circle", radius);
    bresenham_circle(0, 0, radius);
}

static void key(int k) { radius = resize_radius(k, radius); }

int main(int argc, char **argv)
{
    return run(argc, argv, "16 - Bresenham circle", draw, key, 0);
}
