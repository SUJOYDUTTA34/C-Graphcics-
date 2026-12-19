#include "canvas.h"

static void wheel(int x, int y, double angle)
{
    disk(x, y, 37, INK);
    disk(x, y, 24, RGB(103, 124, 146));
    for (int i = 0; i < 5; ++i) {
        double t = angle + 2*PI*i/5;
        line(x, y, x + (int)round(20*cos(t)), y + (int)round(20*sin(t)), 5, PAPER);
    }
    disk(x, y, 8, INK);
}

static void car(int x, double angle)
{
    COLORREF red = RGB(223, 57, 59), glass = RGB(183, 229, 244);
    oval(x+151, 438, 174, 12, RGB(38, 49, 69));

    /* All horizontal positions are relative to the rear bumper. */
    POINT roof[] = {{x+37, 345}, {x+84, 276}, {x+180, 276}, {x+246, 345}};
    POINT back[] = {{x+59, 335}, {x+91, 287}, {x+124, 287}, {x+124, 335}};
    POINT front[] = {{x+136, 335}, {x+136, 287}, {x+175, 287}, {x+222, 335}};
    polygon(roof, 4, red);
    polygon(back, 4, glass);
    polygon(front, 4, glass);
    POINT body[] = {{x, 407}, {x, 358}, {x+31, 340}, {x+231, 340},
                    {x+294, 355}, {x+312, 380}, {x+312, 407}};
    polygon(body, 7, red);
    box(x+1, 388, x+311, 407, RGB(172, 43, 58));
    box(x+145, 351, x+169, 356, PAPER);
    box(x+4, 363, x+23, 377, GOLD);
    oval(x+293, 372, 11, 8, RGB(255, 246, 192));
    wheel(x+66, 404, angle);
    wheel(x+246, 404, angle);
}

static void draw(void)
{
    clear_canvas(RGB(149, 214, 239));
    disk(724, 94, 53, RGB(255, 223, 118));
    oval(213, 108, 101, 23, PAPER);
    disk(188, 89, 36, PAPER);
    disk(239, 96, 28, PAPER);
    oval(170, 348, 387, 154, RGB(84, 165, 145));
    oval(752, 356, 425, 134, RGB(83, 185, 131));
    box(0, 325, WIDTH, 382, RGB(128, 196, 100));
    box(0, 382, WIDTH, HEIGHT, RGB(61, 76, 97));
    box(0, 382, WIDTH, 388, PAPER);
    for (int i = 0; i < WIDTH; i += 150)
        box(i, 481, i+88, 490, RGB(255, 223, 118));

    /* Start in the middle. Wrap only after the car leaves the window.
       A rolling wheel turns by distance / radius radians. */
    int distance = (int)((frame + 210) % 420) * 3;
    int x = distance - 330;
    car(x, distance / 37.0);
    label(450, 551, 19, PAPER, paused ? "Space to resume" : "Space to pause");
}

int main(int argc, char **argv)
{
    return run(argc, argv, "14 - Moving car", draw, NULL, 1);
}
