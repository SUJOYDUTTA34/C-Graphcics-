#include "canvas.h"

static void draw(void)
{
    clear_canvas(INK);
    POINT corner[] = {{135, 100}, {765, 100}, {765, 500}, {135, 500}};
    POINT center = {(corner[0].x + corner[2].x) / 2,
                    (corner[0].y + corner[2].y) / 2};
    COLORREF colors[] = {GOLD, CORAL, BLUE, MINT};

    /* Each side and the intersection of the diagonals form one triangle. */
    for (int i = 0; i < 4; ++i) {
        POINT part[] = {corner[i], corner[(i+1) % 4], center};
        polygon(part, 3, colors[i]);
    }
    for (int i = 0; i < 4; ++i) {
        POINT a = corner[i], b = corner[(i+1) % 4];
        line(a.x, a.y, b.x, b.y, 5, PAPER);
    }
    line(corner[0].x, corner[0].y, corner[2].x, corner[2].y, 5, PAPER);
    line(corner[1].x, corner[1].y, corner[3].x, corner[3].y, 5, PAPER);
}

int main(int argc, char **argv)
{
    return run(argc, argv, "07 - Four colored parts of a rectangle", draw, NULL, 0);
}
