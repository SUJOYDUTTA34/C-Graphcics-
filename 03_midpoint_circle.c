#include "graph.h"

static int radius = 18;

static void midpoint_circle(int cx, int cy, int r)
{
    int x = 0, y = r;
    int decision = 1 - r;
    while (x <= y) {
        plot_eight(cx, cy, x, y);
        /* Choose between (x+1, y) and (x+1, y-1). */
        if (decision < 0) {
            decision += 2*x + 3;
        } else {
            decision += 2*(x-y) + 5;
            --y;
        }
        ++x;
    }
}

static void draw(void)
{
    circle_graph("Midpoint circle", radius);
    midpoint_circle(0, 0, radius);
}

static void key(int k) { radius = resize_radius(k, radius); }

int main(int argc, char **argv)
{
    return run(argc, argv, "03 - Midpoint circle", draw, key, 0);
}
