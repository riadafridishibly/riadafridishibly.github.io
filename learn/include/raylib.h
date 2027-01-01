/*
 * raylib.h - web playground subset
 *
 * Function names, types, colors and key codes match raylib 5.x, so programs
 * written against this header also compile against the real raylib.
 * Drawing is done by JavaScript on an HTML canvas. Audio, textures, fonts,
 * 3D and shaders are not available.
 */
#ifndef RAYLIB_H
#define RAYLIB_H

#include <stdbool.h>
#include <stdarg.h>
#include <stdio.h>
#include <math.h>

#define RAYLIB_VERSION "5.5-web-subset"

#ifndef PI
#define PI 3.14159265358979323846f
#endif
#define DEG2RAD (PI / 180.0f)
#define RAD2DEG (180.0f / PI)

#define CLITERAL(type) (type)

/* ---------------------------------------------------------------- types */

typedef struct Vector2 { float x; float y; } Vector2;
typedef struct Vector3 { float x; float y; float z; } Vector3;
typedef struct Color { unsigned char r; unsigned char g; unsigned char b; unsigned char a; } Color;
typedef struct Rectangle { float x; float y; float width; float height; } Rectangle;
typedef struct Camera2D { Vector2 offset; Vector2 target; float rotation; float zoom; } Camera2D;

/* --------------------------------------------------------------- colors */

#define LIGHTGRAY  CLITERAL(Color){ 200, 200, 200, 255 }
#define GRAY       CLITERAL(Color){ 130, 130, 130, 255 }
#define DARKGRAY   CLITERAL(Color){ 80, 80, 80, 255 }
#define YELLOW     CLITERAL(Color){ 253, 249, 0, 255 }
#define GOLD       CLITERAL(Color){ 255, 203, 0, 255 }
#define ORANGE     CLITERAL(Color){ 255, 161, 0, 255 }
#define PINK       CLITERAL(Color){ 255, 109, 194, 255 }
#define RED        CLITERAL(Color){ 230, 41, 55, 255 }
#define MAROON     CLITERAL(Color){ 190, 33, 55, 255 }
#define GREEN      CLITERAL(Color){ 0, 228, 48, 255 }
#define LIME       CLITERAL(Color){ 0, 158, 47, 255 }
#define DARKGREEN  CLITERAL(Color){ 0, 117, 44, 255 }
#define SKYBLUE    CLITERAL(Color){ 102, 191, 255, 255 }
#define BLUE       CLITERAL(Color){ 0, 121, 241, 255 }
#define DARKBLUE   CLITERAL(Color){ 0, 82, 172, 255 }
#define PURPLE     CLITERAL(Color){ 200, 122, 255, 255 }
#define VIOLET     CLITERAL(Color){ 135, 60, 190, 255 }
#define DARKPURPLE CLITERAL(Color){ 112, 31, 126, 255 }
#define BEIGE      CLITERAL(Color){ 211, 176, 131, 255 }
#define BROWN      CLITERAL(Color){ 127, 106, 79, 255 }
#define DARKBROWN  CLITERAL(Color){ 76, 63, 47, 255 }
#define WHITE      CLITERAL(Color){ 255, 255, 255, 255 }
#define BLACK      CLITERAL(Color){ 0, 0, 0, 255 }
#define BLANK      CLITERAL(Color){ 0, 0, 0, 0 }
#define MAGENTA    CLITERAL(Color){ 255, 0, 255, 255 }
#define RAYWHITE   CLITERAL(Color){ 245, 245, 245, 255 }

/* ------------------------------------------------------------ key codes */

typedef enum {
    KEY_NULL = 0,
    KEY_APOSTROPHE = 39, KEY_COMMA = 44, KEY_MINUS = 45, KEY_PERIOD = 46, KEY_SLASH = 47,
    KEY_ZERO = 48, KEY_ONE = 49, KEY_TWO = 50, KEY_THREE = 51, KEY_FOUR = 52,
    KEY_FIVE = 53, KEY_SIX = 54, KEY_SEVEN = 55, KEY_EIGHT = 56, KEY_NINE = 57,
    KEY_SEMICOLON = 59, KEY_EQUAL = 61,
    KEY_A = 65, KEY_B = 66, KEY_C = 67, KEY_D = 68, KEY_E = 69, KEY_F = 70, KEY_G = 71,
    KEY_H = 72, KEY_I = 73, KEY_J = 74, KEY_K = 75, KEY_L = 76, KEY_M = 77, KEY_N = 78,
    KEY_O = 79, KEY_P = 80, KEY_Q = 81, KEY_R = 82, KEY_S = 83, KEY_T = 84, KEY_U = 85,
    KEY_V = 86, KEY_W = 87, KEY_X = 88, KEY_Y = 89, KEY_Z = 90,
    KEY_LEFT_BRACKET = 91, KEY_BACKSLASH = 92, KEY_RIGHT_BRACKET = 93, KEY_GRAVE = 96,
    KEY_SPACE = 32, KEY_ESCAPE = 256, KEY_ENTER = 257, KEY_TAB = 258, KEY_BACKSPACE = 259,
    KEY_INSERT = 260, KEY_DELETE = 261, KEY_RIGHT = 262, KEY_LEFT = 263, KEY_DOWN = 264,
    KEY_UP = 265, KEY_PAGE_UP = 266, KEY_PAGE_DOWN = 267, KEY_HOME = 268, KEY_END = 269,
    KEY_F1 = 290, KEY_F2 = 291, KEY_F3 = 292, KEY_F4 = 293, KEY_F5 = 294, KEY_F6 = 295,
    KEY_F7 = 296, KEY_F8 = 297, KEY_F9 = 298, KEY_F10 = 299, KEY_F11 = 300, KEY_F12 = 301,
    KEY_LEFT_SHIFT = 340, KEY_LEFT_CONTROL = 341, KEY_LEFT_ALT = 342,
    KEY_RIGHT_SHIFT = 344, KEY_RIGHT_CONTROL = 345, KEY_RIGHT_ALT = 346
} KeyboardKey;

typedef enum {
    MOUSE_BUTTON_LEFT = 0,
    MOUSE_BUTTON_RIGHT = 1,
    MOUSE_BUTTON_MIDDLE = 2
} MouseButton;

#define MOUSE_LEFT_BUTTON   MOUSE_BUTTON_LEFT
#define MOUSE_RIGHT_BUTTON  MOUSE_BUTTON_RIGHT
#define MOUSE_MIDDLE_BUTTON MOUSE_BUTTON_MIDDLE

/* ----------------------------------------------- imports from JavaScript */

#define RL_IMPORT(name) __attribute__((import_module("raylib"), import_name(#name)))

RL_IMPORT(InitWindow) void InitWindow(int width, int height, const char *title);
RL_IMPORT(CloseWindow) void CloseWindow(void);
RL_IMPORT(WindowShouldClose) bool WindowShouldClose(void);
RL_IMPORT(IsWindowReady) bool IsWindowReady(void);
RL_IMPORT(SetWindowTitle) void SetWindowTitle(const char *title);
RL_IMPORT(GetScreenWidth) int GetScreenWidth(void);
RL_IMPORT(GetScreenHeight) int GetScreenHeight(void);
RL_IMPORT(SetTargetFPS) void SetTargetFPS(int fps);
RL_IMPORT(GetFPS) int GetFPS(void);
RL_IMPORT(GetFrameTime) float GetFrameTime(void);
RL_IMPORT(GetTime) double GetTime(void);
RL_IMPORT(WaitTime) void WaitTime(double seconds);
RL_IMPORT(SetExitKey) void SetExitKey(int key);

RL_IMPORT(BeginDrawing) void BeginDrawing(void);
RL_IMPORT(EndDrawing) void EndDrawing(void);

RL_IMPORT(GetRandomValue) int GetRandomValue(int min, int max);
RL_IMPORT(SetRandomSeed) void SetRandomSeed(unsigned int seed);

RL_IMPORT(IsKeyPressed) bool IsKeyPressed(int key);
RL_IMPORT(IsKeyDown) bool IsKeyDown(int key);
RL_IMPORT(IsKeyReleased) bool IsKeyReleased(int key);
RL_IMPORT(IsKeyUp) bool IsKeyUp(int key);
RL_IMPORT(GetKeyPressed) int GetKeyPressed(void);
RL_IMPORT(GetCharPressed) int GetCharPressed(void);

RL_IMPORT(IsMouseButtonPressed) bool IsMouseButtonPressed(int button);
RL_IMPORT(IsMouseButtonDown) bool IsMouseButtonDown(int button);
RL_IMPORT(IsMouseButtonReleased) bool IsMouseButtonReleased(int button);
RL_IMPORT(IsMouseButtonUp) bool IsMouseButtonUp(int button);
RL_IMPORT(GetMouseX) int GetMouseX(void);
RL_IMPORT(GetMouseY) int GetMouseY(void);
RL_IMPORT(GetMouseWheelMove) float GetMouseWheelMove(void);

RL_IMPORT(MeasureText) int MeasureText(const char *text, int fontSize);
RL_IMPORT(DrawFPS) void DrawFPS(int posX, int posY);

/* Colors are packed into one unsigned int (r | g<<8 | b<<16 | a<<24). */
#define RL_RGBA(c) ((unsigned)(c).r | ((unsigned)(c).g << 8) | ((unsigned)(c).b << 16) | ((unsigned)(c).a << 24))

RL_IMPORT(rl_clear) void rl_clear(unsigned color);
RL_IMPORT(rl_pixel) void rl_pixel(float x, float y, unsigned color);
RL_IMPORT(rl_line) void rl_line(float x1, float y1, float x2, float y2, float thick, unsigned color);
RL_IMPORT(rl_circle) void rl_circle(float x, float y, float radius, unsigned color, int filled);
RL_IMPORT(rl_sector) void rl_sector(float x, float y, float radius, float startAngle, float endAngle, unsigned color, int filled);
RL_IMPORT(rl_ellipse) void rl_ellipse(float x, float y, float rh, float rv, unsigned color, int filled);
RL_IMPORT(rl_ring) void rl_ring(float x, float y, float inner, float outer, float startAngle, float endAngle, unsigned color);
RL_IMPORT(rl_rect) void rl_rect(float x, float y, float w, float h, unsigned color);
RL_IMPORT(rl_rect_pro) void rl_rect_pro(float x, float y, float w, float h, float ox, float oy, float rotation, unsigned color);
RL_IMPORT(rl_rect_lines) void rl_rect_lines(float x, float y, float w, float h, float thick, unsigned color);
RL_IMPORT(rl_rect_rounded) void rl_rect_rounded(float x, float y, float w, float h, float roundness, float thick, unsigned color);
RL_IMPORT(rl_rect_gradient) void rl_rect_gradient(float x, float y, float w, float h, unsigned c1, unsigned c2, int vertical);
RL_IMPORT(rl_triangle) void rl_triangle(float x1, float y1, float x2, float y2, float x3, float y3, unsigned color, int filled);
RL_IMPORT(rl_poly) void rl_poly(float x, float y, int sides, float radius, float rotation, float thick, unsigned color);
RL_IMPORT(rl_text) void rl_text(const char *text, float x, float y, float size, unsigned color);
RL_IMPORT(rl_begin_mode2d) void rl_begin_mode2d(float ox, float oy, float tx, float ty, float rotation, float zoom);
RL_IMPORT(EndMode2D) void EndMode2D(void);

/* ------------------------------------------- raylib API (inline wrappers) */

static inline Vector2 GetMousePosition(void) { return (Vector2){ (float)GetMouseX(), (float)GetMouseY() }; }

static inline void ClearBackground(Color c) { rl_clear(RL_RGBA(c)); }

static inline void DrawPixel(int x, int y, Color c) { rl_pixel((float)x, (float)y, RL_RGBA(c)); }
static inline void DrawPixelV(Vector2 p, Color c) { rl_pixel(p.x, p.y, RL_RGBA(c)); }

static inline void DrawLine(int x1, int y1, int x2, int y2, Color c) { rl_line(x1 + 0.5f, y1 + 0.5f, x2 + 0.5f, y2 + 0.5f, 1.0f, RL_RGBA(c)); }
static inline void DrawLineV(Vector2 a, Vector2 b, Color c) { rl_line(a.x, a.y, b.x, b.y, 1.0f, RL_RGBA(c)); }
static inline void DrawLineEx(Vector2 a, Vector2 b, float thick, Color c) { rl_line(a.x, a.y, b.x, b.y, thick, RL_RGBA(c)); }

static inline void DrawCircle(int cx, int cy, float r, Color c) { rl_circle((float)cx, (float)cy, r, RL_RGBA(c), 1); }
static inline void DrawCircleV(Vector2 center, float r, Color c) { rl_circle(center.x, center.y, r, RL_RGBA(c), 1); }
static inline void DrawCircleLines(int cx, int cy, float r, Color c) { rl_circle((float)cx, (float)cy, r, RL_RGBA(c), 0); }
static inline void DrawCircleLinesV(Vector2 center, float r, Color c) { rl_circle(center.x, center.y, r, RL_RGBA(c), 0); }
static inline void DrawCircleSector(Vector2 center, float r, float startAngle, float endAngle, int segments, Color c) { (void)segments; rl_sector(center.x, center.y, r, startAngle, endAngle, RL_RGBA(c), 1); }
static inline void DrawCircleSectorLines(Vector2 center, float r, float startAngle, float endAngle, int segments, Color c) { (void)segments; rl_sector(center.x, center.y, r, startAngle, endAngle, RL_RGBA(c), 0); }
static inline void DrawRing(Vector2 center, float inner, float outer, float startAngle, float endAngle, int segments, Color c) { (void)segments; rl_ring(center.x, center.y, inner, outer, startAngle, endAngle, RL_RGBA(c)); }
static inline void DrawEllipse(int cx, int cy, float rh, float rv, Color c) { rl_ellipse((float)cx, (float)cy, rh, rv, RL_RGBA(c), 1); }
static inline void DrawEllipseLines(int cx, int cy, float rh, float rv, Color c) { rl_ellipse((float)cx, (float)cy, rh, rv, RL_RGBA(c), 0); }

static inline void DrawRectangle(int x, int y, int w, int h, Color c) { rl_rect((float)x, (float)y, (float)w, (float)h, RL_RGBA(c)); }
static inline void DrawRectangleV(Vector2 pos, Vector2 size, Color c) { rl_rect(pos.x, pos.y, size.x, size.y, RL_RGBA(c)); }
static inline void DrawRectangleRec(Rectangle r, Color c) { rl_rect(r.x, r.y, r.width, r.height, RL_RGBA(c)); }
static inline void DrawRectanglePro(Rectangle r, Vector2 origin, float rotation, Color c) { rl_rect_pro(r.x, r.y, r.width, r.height, origin.x, origin.y, rotation, RL_RGBA(c)); }
static inline void DrawRectangleLines(int x, int y, int w, int h, Color c) { rl_rect_lines((float)x, (float)y, (float)w, (float)h, 1.0f, RL_RGBA(c)); }
static inline void DrawRectangleLinesEx(Rectangle r, float thick, Color c) { rl_rect_lines(r.x, r.y, r.width, r.height, thick, RL_RGBA(c)); }
static inline void DrawRectangleRounded(Rectangle r, float roundness, int segments, Color c) { (void)segments; rl_rect_rounded(r.x, r.y, r.width, r.height, roundness, 0.0f, RL_RGBA(c)); }
static inline void DrawRectangleRoundedLines(Rectangle r, float roundness, int segments, Color c) { (void)segments; rl_rect_rounded(r.x, r.y, r.width, r.height, roundness, 1.0f, RL_RGBA(c)); }
static inline void DrawRectangleRoundedLinesEx(Rectangle r, float roundness, int segments, float thick, Color c) { (void)segments; rl_rect_rounded(r.x, r.y, r.width, r.height, roundness, thick, RL_RGBA(c)); }
static inline void DrawRectangleGradientV(int x, int y, int w, int h, Color top, Color bottom) { rl_rect_gradient((float)x, (float)y, (float)w, (float)h, RL_RGBA(top), RL_RGBA(bottom), 1); }
static inline void DrawRectangleGradientH(int x, int y, int w, int h, Color left, Color right) { rl_rect_gradient((float)x, (float)y, (float)w, (float)h, RL_RGBA(left), RL_RGBA(right), 0); }

static inline void DrawTriangle(Vector2 a, Vector2 b, Vector2 c, Color col) { rl_triangle(a.x, a.y, b.x, b.y, c.x, c.y, RL_RGBA(col), 1); }
static inline void DrawTriangleLines(Vector2 a, Vector2 b, Vector2 c, Color col) { rl_triangle(a.x, a.y, b.x, b.y, c.x, c.y, RL_RGBA(col), 0); }
static inline void DrawPoly(Vector2 center, int sides, float radius, float rotation, Color c) { rl_poly(center.x, center.y, sides, radius, rotation, 0.0f, RL_RGBA(c)); }
static inline void DrawPolyLines(Vector2 center, int sides, float radius, float rotation, Color c) { rl_poly(center.x, center.y, sides, radius, rotation, 1.0f, RL_RGBA(c)); }
static inline void DrawPolyLinesEx(Vector2 center, int sides, float radius, float rotation, float thick, Color c) { rl_poly(center.x, center.y, sides, radius, rotation, thick, RL_RGBA(c)); }

static inline void DrawText(const char *text, int x, int y, int fontSize, Color c) { rl_text(text, (float)x, (float)y, (float)fontSize, RL_RGBA(c)); }

static inline void BeginMode2D(Camera2D cam) { rl_begin_mode2d(cam.offset.x, cam.offset.y, cam.target.x, cam.target.y, cam.rotation, cam.zoom); }

/* Returns a pointer to one of a few static buffers, like raylib does. */
static inline const char *TextFormat(const char *fmt, ...)
{
    static char buffers[4][1024];
    static int index = 0;
    char *buf = buffers[index];
    index = (index + 1) % 4;
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof buffers[0], fmt, args);
    va_end(args);
    return buf;
}

static inline Color Fade(Color c, float alpha)
{
    if (alpha < 0.0f) alpha = 0.0f;
    if (alpha > 1.0f) alpha = 1.0f;
    c.a = (unsigned char)(255.0f * alpha);
    return c;
}
static inline Color ColorAlpha(Color c, float alpha) { return Fade(c, alpha); }

/* ------------------------------------------------------------ collisions */

static inline bool CheckCollisionRecs(Rectangle a, Rectangle b)
{
    return a.x < b.x + b.width && a.x + a.width > b.x &&
           a.y < b.y + b.height && a.y + a.height > b.y;
}

static inline bool CheckCollisionCircles(Vector2 c1, float r1, Vector2 c2, float r2)
{
    float dx = c2.x - c1.x, dy = c2.y - c1.y;
    return dx * dx + dy * dy <= (r1 + r2) * (r1 + r2);
}

static inline bool CheckCollisionPointRec(Vector2 p, Rectangle r)
{
    return p.x >= r.x && p.x < r.x + r.width && p.y >= r.y && p.y < r.y + r.height;
}

static inline bool CheckCollisionPointCircle(Vector2 p, Vector2 center, float radius)
{
    float dx = p.x - center.x, dy = p.y - center.y;
    return dx * dx + dy * dy <= radius * radius;
}

static inline bool CheckCollisionCircleRec(Vector2 center, float radius, Rectangle r)
{
    float cx = center.x < r.x ? r.x : (center.x > r.x + r.width ? r.x + r.width : center.x);
    float cy = center.y < r.y ? r.y : (center.y > r.y + r.height ? r.y + r.height : center.y);
    float dx = center.x - cx, dy = center.y - cy;
    return dx * dx + dy * dy <= radius * radius;
}

#endif /* RAYLIB_H */
