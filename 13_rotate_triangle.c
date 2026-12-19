#include "graph.h"

static int angle = 120;

static void draw(void)
{
    POINT original[] = {{3, 2}, {18, 2}, {8, 14}};
    POINT rotated[3];
    double t = angle * PI / 180.0;

    /* Apply the rotation matrix to every vertex about (0,0). */
    for (int i = 0; i < 3; ++i) {
        int x = original[i].x, y = original[i].y;
        rotated[i].x = (int)round(x*cos(t) - y*sin(t));
        rotated[i].y = (int)round(x*sin(t) + y*cos(t));
    }

    char details[100];
    sprintf(details, "Angle  %d degrees          Pivot  (0, 0)", angle);
    graph("Rotation of a triangle", details, "Left and right rotate by 5 degrees     /     R resets");
    legend();
    triangle(original, GOLD);
    triangle(rotated, MINT);
    disk(sx(0), sy(0), 5, PAPER);
}

static void key(int k)
{
    if (k == VK_LEFT)  angle = (angle + 5) % 360;
    if (k == VK_RIGHT) angle = (angle + 355) % 360;
    if (k == 'R') angle = 120;
}

int main(int argc, char **argv)
{
    return run(argc, argv, "13 - Rotate a triangle", draw, key, 0);
}
