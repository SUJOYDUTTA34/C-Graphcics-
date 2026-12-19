#include "canvas.h"

static void draw(void)
{
    clear_canvas(INK);

    /* Draw a nose in profile. */
    disk(450, 163, 103, RGB(31, 56, 81));
    POINT outline[] = {{442, 97}, {439, 129}, {430, 154}, {403, 186},
                       {404, 196}, {418, 204}, {454, 204}};
    POINT nostril[] = {{452, 204}, {466, 195}, {479, 195}, {487, 203},
                       {496, 195}, {498, 181}, {490, 169}};
    stroke(outline, 7, 7, MINT);
    stroke(nostril, 7, 7, MINT);

    /* Hindi "नाक" = NA + vowel sign AA + KA, in Unicode. */
    wide_text(450, 377, 164, PAPER, L"Nirmala UI", L"\u0928\u093E\u0915");
    label(450, 510, 32, GOLD, "Nose");
}

int main(int argc, char **argv)
{
    return run(argc, argv, "12 - Nose in Hindi", draw, NULL, 0);
}
