#include "graph.h"

static int radius = 18;

static void polar_circle(int cx, int cy, int r)
{
    /* Sample one octant, then reflect its rounded pixels for exact symmetry. */
    int samples = (int)ceil(PI * r / 2);
    if (r == 0) {
        plot(cx, cy, MINT);
        return;
    }
    for (int i = 0; i <= samples; ++i) {
        double theta = (PI / 4) * i / samples;
        int x = (int)round(r * cos(theta));
        int y = (int)round(r * sin(theta));
        plot_eight(cx, cy, x, y);
    }
}

static void draw(void)
{
    circle_graph("Circle using polar coordinates", radius);
    polar_circle(0, 0, radius);
}

static void key(int k) { radius = resize_radius(k, radius); }

int main(int argc, char **argv)
{
    return run(argc, argv, "15 - Polar circle", draw, key, 0);
}
