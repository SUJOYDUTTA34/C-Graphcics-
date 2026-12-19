#include "graph.h"

static int angle = 60;

static void draw(void)
{
    POINT a = {-8, -3}, b = {10, -3};
    double t = angle * PI / 180.0;
    int dx = b.x - a.x, dy = b.y - a.y;

    /* Move the pivot to the origin, rotate, then add the pivot back. */
    POINT rotated = {
        a.x + (int)round(dx*cos(t) - dy*sin(t)),
        a.y + (int)round(dx*sin(t) + dy*cos(t))
    };

    char details[100];
    sprintf(details, "Angle  %d degrees          Pivot  (-8, -3)", angle);
    graph("Rotation of a line", details, "Left and right rotate by 5 degrees     /     R resets");
    legend();
    segment(a, b, GOLD);
    segment(a, rotated, MINT);
    disk(sx(a.x), sy(a.y), 6, PAPER);
}

static void key(int k)
{
    if (k == VK_LEFT)  angle = (angle + 5) % 360;
    if (k == VK_RIGHT) angle = (angle + 355) % 360;
    if (k == 'R') angle = 60;
}

int main(int argc, char **argv)
{
    return run(argc, argv, "04 - Rotate a line", draw, key, 0);
}
