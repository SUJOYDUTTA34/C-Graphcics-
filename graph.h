#ifndef GRAPH_H
#define GRAPH_H
#include "canvas.h"

/* Cartesian coordinates, with each pixel magnified for the raster exercises. */
static inline int sx(int x) { return 450 + 10*x; }
static inline int sy(int y) { return 315 - 10*y; }

static inline void plot(int x, int y, COLORREF color)
{
    box(sx(x)-4, sy(y)-4, sx(x)+5, sy(y)+5, color);
}

static inline void graph(const char *title, const char *details, const char *keys)
{
    clear_canvas(INK);
    label(450, 33, 30, PAPER, title);
    label(450, 72, 19, MUTED, details);
    COLORREF grid = RGB(37, 54, 77), axis = RGB(100, 125, 151);
    for (int x = -40; x <= 40; ++x)
        line(sx(x), sy(21), sx(x), sy(-21), 1, x == 0 ? axis : grid);
    for (int y = -21; y <= 21; ++y)
        line(sx(-40), sy(y), sx(40), sy(y), 1, y == 0 ? axis : grid);

    char number[16];
    for (int x = -40; x <= 40; x += 10) {
        sprintf(number, "%d", x);
        label(sx(x), 542, 14, MUTED, number);
    }
    for (int y = -20; y <= 20; y += 10) {
        sprintf(number, "%d", y);
        label(26, sy(y), 14, MUTED, number);
    }
    label(870, sy(0), 16, MUTED, "x");
    label(450, 575, 17, PAPER, keys);
}

static inline void segment(POINT a, POINT b, COLORREF color)
{
    line(sx(a.x), sy(a.y), sx(b.x), sy(b.y), 3, color);
    disk(sx(a.x), sy(a.y), 5, color);
    disk(sx(b.x), sy(b.y), 5, color);
}

static inline void legend(void)
{
    label(105, 71, 17, GOLD, "Original");
    label(795, 71, 17, MINT, "Transformed");
}

static inline void triangle(const POINT p[3], COLORREF color)
{
    for (int i = 0; i < 3; ++i)
        segment(p[i], p[(i+1) % 3], color);
}

static inline void line_graph(const char *title, int x1, int y1, int x2, int y2)
{
    char details[100];
    sprintf(details, "Start  (%d, %d)           End  (%d, %d)", x1, y1, x2, y2);
    graph(title, details, "Arrow keys move the end point     /     R resets");
}

static inline void move_end(int key, int *x, int *y)
{
    if (key == VK_LEFT)  --*x;
    if (key == VK_RIGHT) ++*x;
    if (key == VK_DOWN)  --*y;
    if (key == VK_UP)    ++*y;
    *x = clamp(*x, -40, 40);
    *y = clamp(*y, -21, 21);
}

static inline void circle_graph(const char *title, int radius)
{
    char details[80];
    sprintf(details, "Center  (0, 0)           Radius  %d", radius);
    graph(title, details, "Up and down change the radius     /     R resets");
}

static inline int resize_radius(int key, int radius)
{
    if (key == VK_UP) ++radius;
    if (key == VK_DOWN) --radius;
    if (key == 'R') radius = 18;
    return clamp(radius, 0, 21);
}

/* Mirror a point in one octant into the other seven octants. */
static inline void plot_eight(int cx, int cy, int x, int y)
{
    plot(cx+x, cy+y, MINT);
    plot(cx-x, cy+y, MINT);
    plot(cx+x, cy-y, MINT);
    plot(cx-x, cy-y, MINT);
    plot(cx+y, cy+x, MINT);
    plot(cx-y, cy+x, MINT);
    plot(cx+y, cy-x, MINT);
    plot(cx-y, cy-x, MINT);
}
#endif
