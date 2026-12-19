#include "canvas.h"

static void draw(void)
{
    clear_canvas(INK);
    box(185, 35, 715, 565, GOLD);
    box(190, 40, 710, 560, RGB(26, 53, 81));

    /* Four equal circles pass through the center of the square tile. */
    const int r = 120;
    POINT centers[] = {{450, 180}, {570, 300}, {450, 420}, {330, 300}};
    COLORREF colors[] = {MINT, BLUE, CORAL, GOLD};

    for (int y = 60; y <= 540; ++y) {
        for (int x = 210; x <= 690; ++x) {
            int count = 0;
            COLORREF color = INK;
            for (int i = 0; i < 4; ++i) {
                int dx = x - centers[i].x, dy = y - centers[i].y;
                if (dx*dx + dy*dy <= r*r) {
                    ++count;
                    color = colors[i];
                }
            }
            /* The overlapping regions make four white petals. */
            if (count > 0)
                SetPixelV(canvas, x, y, count > 1 ? PAPER : color);
        }
    }
}

int main(int argc, char **argv)
{
    return run(argc, argv, "08 - Four-circle tile", draw, NULL, 0);
}
