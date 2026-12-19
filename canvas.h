#ifndef CANVAS_H
#define CANVAS_H

/* Small C drawing helpers for MinGW. Coordinates here are screen pixels,
   measured right and down from the top left of a 900 x 600 window. */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

enum { WIDTH = 900, HEIGHT = 600 };
#define PI 3.14159265358979323846
#define INK    RGB(16, 27, 46)
#define PAPER  RGB(244, 249, 255)
#define MUTED  RGB(161, 183, 209)
#define MINT   RGB(69, 228, 196)
#define GOLD   RGB(255, 187, 83)
#define CORAL  RGB(255, 112, 103)
#define BLUE   RGB(105, 168, 255)

static HDC canvas;
static unsigned frame;
static void (*paint_scene)(void);
static void (*handle_key)(int);
static int paused;

static inline int clamp(int value, int low, int high)
{
    return value < low ? low : (value > high ? high : value);
}

static inline void box(int left, int top, int right, int bottom, COLORREF color)
{
    RECT r = {left, top, right, bottom};
    SetDCBrushColor(canvas, color);
    FillRect(canvas, &r, (HBRUSH)GetStockObject(DC_BRUSH));
}

static inline void line(int x1, int y1, int x2, int y2, int width, COLORREF color)
{
    HPEN pen = CreatePen(PS_SOLID, width, color);
    HGDIOBJ previous = SelectObject(canvas, pen);
    MoveToEx(canvas, x1, y1, NULL);
    LineTo(canvas, x2, y2);
    SelectObject(canvas, previous);
    DeleteObject(pen);
}

static inline void oval(int x, int y, int rx, int ry, COLORREF color)
{
    SetDCBrushColor(canvas, color);
    Ellipse(canvas, x - rx, y - ry, x + rx + 1, y + ry + 1);
}

static inline void disk(int x, int y, int radius, COLORREF color)
{
    oval(x, y, radius, radius, color);
}

static inline void polygon(const POINT points[], int count, COLORREF color)
{
    SetDCBrushColor(canvas, color);
    Polygon(canvas, points, count);
}

static inline void stroke(const POINT points[], int count, int width, COLORREF color)
{
    for (int i = 1; i < count; ++i)
        line(points[i-1].x, points[i-1].y, points[i].x, points[i].y, width, color);
}

/* Center a single line of text at (x,y). */
static inline void wide_text(int x, int y, int size, COLORREF color,
                             const wchar_t *font_name, const wchar_t *s)
{
    HFONT font = CreateFontW(-size, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                             DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, font_name);
    HGDIOBJ previous = SelectObject(canvas, font);
    RECT r = {x - WIDTH, y - HEIGHT, x + WIDTH, y + HEIGHT};
    SetTextColor(canvas, color);
    DrawTextW(canvas, s, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    SelectObject(canvas, previous);
    DeleteObject(font);
}

static inline void label(int x, int y, int size, COLORREF color, const char *s)
{
    wchar_t text[256];
    if (MultiByteToWideChar(CP_UTF8, 0, s, -1, text, 256))
        wide_text(x, y, size, color, L"Segoe UI", text);
}

static inline void clear_canvas(COLORREF color)
{
    box(0, 0, WIDTH, HEIGHT, color);
}

static LRESULT CALLBACK window_proc(HWND window, UINT message, WPARAM key, LPARAM data)
{
    switch (message) {
    case WM_KEYDOWN:
        if (key == VK_ESCAPE) {
            DestroyWindow(window);
            return 0;
        }
        if (key == VK_SPACE && !(data & (1L << 30))) paused = !paused;
        if (handle_key) handle_key((int)key);
        InvalidateRect(window, NULL, FALSE);
        return 0;
    case WM_TIMER:
        if (!paused) {
            ++frame;
            InvalidateRect(window, NULL, FALSE);
        }
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC screen = BeginPaint(window, &ps);
        paint_scene();
        BitBlt(screen, 0, 0, WIDTH, HEIGHT, canvas, 0, 0, SRCCOPY);
        EndPaint(window, &ps);
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(window, message, key, data);
}

static int show_window(const char *title, int animated)
{
    HINSTANCE app = GetModuleHandle(NULL);
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = window_proc;
    wc.hInstance = app;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.lpszClassName = "CGraphicsLab";
    if (!RegisterClassA(&wc)) return 1;

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT bounds = {0, 0, WIDTH, HEIGHT};
    AdjustWindowRect(&bounds, style, FALSE);
    HWND window = CreateWindowA(wc.lpszClassName, title, style, CW_USEDEFAULT,
        CW_USEDEFAULT, bounds.right - bounds.left, bounds.bottom - bounds.top,
        NULL, NULL, app, NULL);
    if (!window) return 1;
    if (animated) SetTimer(window, 1, 16, NULL);
    ShowWindow(window, SW_SHOW);
    MSG msg;
    int result;
    while ((result = GetMessage(&msg, NULL, 0, 0)) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return result < 0;
}

/* The same off-screen bitmap can be saved for a practical record. */
static int save_bitmap(const char *path, const BITMAPINFOHEADER *header, void *bits)
{
    BITMAPFILEHEADER file = {0};
    file.bfType = 0x4d42;
    file.bfOffBits = sizeof(file) + sizeof(*header);
    file.bfSize = file.bfOffBits + header->biSizeImage;
    FILE *out = fopen(path, "wb");
    if (!out) return 1;
    GdiFlush();
    int ok = fwrite(&file, sizeof(file), 1, out) == 1 &&
             fwrite(header, sizeof(*header), 1, out) == 1 &&
             fwrite(bits, header->biSizeImage, 1, out) == 1;
    return fclose(out) != 0 || !ok;
}

static int run(int argc, char **argv, const char *title,
               void (*draw)(void), void (*on_key)(int), int animated)
{
    BITMAPINFO info = {0};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = WIDTH;
    info.bmiHeader.biHeight = -HEIGHT;   /* top row first */
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biSizeImage = WIDTH * HEIGHT * 4;
    void *bits;
    canvas = CreateCompatibleDC(NULL);
    if (!canvas) return 1;
    HBITMAP bitmap = CreateDIBSection(canvas, &info, DIB_RGB_COLORS, &bits, NULL, 0);
    if (!bitmap) {
        DeleteDC(canvas);
        return 1;
    }
    HGDIOBJ old_bitmap = SelectObject(canvas, bitmap);
    SelectObject(canvas, GetStockObject(NULL_PEN));
    SelectObject(canvas, GetStockObject(DC_BRUSH));
    SetBkMode(canvas, TRANSPARENT);
    paint_scene = draw;
    handle_key = on_key;
    int status;
    if (argc >= 3 && strcmp(argv[1], "--save") == 0) {
        if (argc > 3) frame = (unsigned)strtoul(argv[3], NULL, 10);
        draw();
        status = save_bitmap(argv[2], &info.bmiHeader, bits);
    } else {
        status = show_window(title, animated);
    }
    SelectObject(canvas, old_bitmap);
    DeleteObject(bitmap);
    DeleteDC(canvas);
    return status;
}
#endif
