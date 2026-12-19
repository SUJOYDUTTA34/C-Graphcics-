#include "graph.h"

static int axis = 'Y';

static void draw(void)
{
    POINT original[] = {{-29, 3}, {-7, 3}, {-23, 18}};
    POINT image[3];

    /* Reflecting about the origin reverses both coordinates. */
    for (int i = 0; i < 3; ++i) {
        int x = original[i].x, y = original[i].y;
        image[i].x = (axis == 'X') ? x : -x;
        image[i].y = (axis == 'Y') ? y : -y;
    }

    const char *about = axis == 'X' ? "Across the x-axis" :
                        axis == 'Y' ? "Across the y-axis" : "Through the origin";
    graph("Reflection", about, "X for x-axis     /     Y for y-axis     /     O for origin");
    if (axis == 'X') line(sx(-40), sy(0), sx(40), sy(0), 2, BLUE);
    if (axis == 'Y') line(sx(0), sy(-21), sx(0), sy(21), 2, BLUE);
    if (axis == 'O') disk(sx(0), sy(0), 5, BLUE);
    legend();
    triangle(original, GOLD);
    triangle(image, MINT);
}

static void key(int k)
{
    if (k == 'X' || k == 'Y' || k == 'O') axis = k;
}

int main(int argc, char **argv)
{
    return run(argc, argv, "10 - Reflection", draw, key, 0);
}
