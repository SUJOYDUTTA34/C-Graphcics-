#include "graph.h"

static int tx = 36, ty = 13;

static void draw(void)
{
    POINT original[] = {{-28, -14}, {-9, -14}, {-22, 1}};
    POINT moved[3];
    for (int i = 0; i < 3; ++i) {
        moved[i].x = original[i].x + tx;
        moved[i].y = original[i].y + ty;
    }

    char details[80];
    sprintf(details, "Horizontal shift  %d          Vertical shift  %d", tx, ty);
    graph("Translation", details, "Arrow keys move the green triangle     /     R resets");
    legend();
    triangle(original, GOLD);
    triangle(moved, MINT);
}

static void key(int k)
{
    if (k == VK_LEFT)  --tx;
    if (k == VK_RIGHT) ++tx;
    if (k == VK_UP)    ++ty;
    if (k == VK_DOWN)  --ty;
    if (k == 'R') { tx = 36; ty = 13; }
    /* Keep all three vertices on the grid. */
    tx = clamp(tx, -12, 49);
    ty = clamp(ty, -7, 20);
}

int main(int argc, char **argv)
{
    return run(argc, argv, "09 - Translation", draw, key, 0);
}
