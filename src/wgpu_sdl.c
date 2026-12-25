// Ultra-thin SDL2 GPU renderer shim for Wang (wgpu)
#include <SDL2/SDL.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "wgpu_font.h"

static SDL_Window *g_win = NULL;
static SDL_Renderer *g_ren = NULL;
static int g_mx = 0, g_my = 0, g_mdown = 0, g_clicked = 0;
static char g_input_buf[256] = {0};
static int g_input_len = 0;

long long wgpu_init(const char *title, long long w, long long h) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return 1;
    g_win = SDL_CreateWindow(title ? title : "wgpu",
                             SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                             (int)w, (int)h,
                             SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!g_win) return 2;
    g_ren = SDL_CreateRenderer(g_win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!g_ren) g_ren = SDL_CreateRenderer(g_win, -1, SDL_RENDERER_SOFTWARE);
    SDL_StartTextInput();
    return g_ren ? 0 : 3;
}

long long wgpu_poll_quit(void) {
    SDL_Event ev;
    g_clicked = 0;
    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_QUIT) return 1;
        if (ev.type == SDL_KEYDOWN && ev.key.keysym.sym == SDLK_ESCAPE) return 1;
        if (ev.type == SDL_KEYDOWN && ev.key.keysym.sym == SDLK_BACKSPACE && g_input_len > 0) {
            g_input_buf[--g_input_len] = '\0';
        }
        if (ev.type == SDL_TEXTINPUT && g_input_len < 254) {
            size_t n = strlen(ev.text.text);
            if (g_input_len + (int)n < 255) {
                memcpy(g_input_buf + g_input_len, ev.text.text, n);
                g_input_len += (int)n;
                g_input_buf[g_input_len] = '\0';
            }
        }
        if (ev.type == SDL_MOUSEMOTION) { g_mx = ev.motion.x; g_my = ev.motion.y; }
        if (ev.type == SDL_MOUSEBUTTONDOWN && ev.button.button == SDL_BUTTON_LEFT) { g_mdown = 1; g_clicked = 1; g_mx = ev.button.x; g_my = ev.button.y; }
        if (ev.type == SDL_MOUSEBUTTONUP && ev.button.button == SDL_BUTTON_LEFT) { g_mdown = 0; }
    }
    return 0;
}

long long wgpu_mouse_x(void) { return g_mx; }
long long wgpu_mouse_y(void) { return g_my; }
long long wgpu_mouse_down(void) { return g_mdown; }
long long wgpu_clicked(void) { return g_clicked; }

void wgpu_rect_outline(long long x, long long y, long long w, long long h, long long r, long long g, long long b) {
    if (!g_ren) return;
    SDL_Rect rc = { (int)x, (int)y, (int)w, (int)h };
    SDL_SetRenderDrawColor(g_ren, (Uint8)r, (Uint8)g, (Uint8)b, 255);
    SDL_RenderDrawRect(g_ren, &rc);
}

void wgpu_text(long long x, long long y, const char *s, long long scale, long long r, long long g, long long b) {
    if (!g_ren || !s) return;
    if (scale < 1) scale = 1;
    SDL_SetRenderDrawColor(g_ren, (Uint8)r, (Uint8)g, (Uint8)b, 255);
    int cx = (int)x;
    for (const char *p = s; *p; p++) {
        const uint8_t *col = WGPU_FONT_5X7[wgpu_glyph_idx(*p)];
        for (int i = 0; i < 5; i++) {
            uint8_t bits = col[i];
            for (int j = 0; j < 7; j++) {
                if (bits & (1 << j)) {
                    SDL_Rect px = { cx + i * (int)scale, (int)y + j * (int)scale, (int)scale, (int)scale };
                    SDL_RenderFillRect(g_ren, &px);
                }
            }
        }
        cx += 6 * (int)scale;
    }
}

const char *wgpu_get_input(void) { return g_input_buf; }

const char *wgpu_get_input_copy(void) {
    char *copy = (char *)malloc((size_t)g_input_len + 1);
    if (!copy) return "";
    memcpy(copy, g_input_buf, (size_t)g_input_len + 1);
    return copy;
}

void wgpu_clear_input(void) {
    g_input_buf[0] = '\0';
    g_input_len = 0;
}

long long wgpu_hit(long long x, long long y, long long w, long long h) {
    return (g_mx >= x && g_mx <= x + w && g_my >= y && g_my <= y + h) ? 1 : 0;
}

void wgpu_clear(long long r, long long g, long long b) {
    if (!g_ren) return;
    SDL_SetRenderDrawColor(g_ren, (Uint8)r, (Uint8)g, (Uint8)b, 255);
    SDL_RenderClear(g_ren);
}

void wgpu_rect(long long x, long long y, long long w, long long h, long long r, long long g, long long b) {
    if (!g_ren) return;
    SDL_Rect rc = { (int)x, (int)y, (int)w, (int)h };
    SDL_SetRenderDrawColor(g_ren, (Uint8)r, (Uint8)g, (Uint8)b, 255);
    SDL_RenderFillRect(g_ren, &rc);
}

void wgpu_present(void) {
    if (g_ren) SDL_RenderPresent(g_ren);
}

void wgpu_sleep(long long ms) {
    SDL_Delay((Uint32)ms);
}

void wgpu_close(void) {
    if (g_ren) { SDL_DestroyRenderer(g_ren); g_ren = NULL; }
    if (g_win) { SDL_DestroyWindow(g_win); g_win = NULL; }
    SDL_Quit();
}
