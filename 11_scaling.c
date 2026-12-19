#include "graph.h"

/* Store tenths so repeated key presses do not accumulate rounding errors. */
static int horizontal = 20, vertical = 20;

static void draw(void)
{
    POINT original[] = {{-10, -6}, {10, -6}, {-3, 7}};
    POINT scaled[3];
    double scale_x = horizontal / 10.0, scale_y = vertical / 10.0;
    for (int i = 0; i < 3; ++i) {
        scaled[i].x = (int)round(original[i].x * scale_x);
        scaled[i].y = (int)round(original[i].y * scale_y);
    }

    char details[100];
    sprintf(details, "X factor  %.1f          Y factor  %.1f", scale_x, scale_y);
    graph("Scaling about the origin", details,
          "Left and right adjust width     /     Up and down adjust height     /     R resets");
    legend();
    triangle(original, GOLD);
    triangle(scaled, MINT);
}

static void key(int k)
{
    if (k == VK_LEFT)  --horizontal;
    if (k == VK_RIGHT) ++horizontal;
    if (k == VK_DOWN)  --vertical;
    if (k == VK_UP)    ++vertical;
    if (k == 'R') horizontal = vertical = 20;
    horizontal = clamp(horizontal, 1, 40);
    vertical = clamp(vertical, 1, 30);
}

int main(int argc, char **argv)
{
    return run(argc, argv, "11 - Scaling", draw, key, 0);
}
