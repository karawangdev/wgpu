// Ultra-thin SDL2 GPU renderer shim for Wang (wgpu)
#include <SDL2/SDL.h>
#include <stdint.h>

static SDL_Window *g_win = NULL;
static SDL_Renderer *g_ren = NULL;

long long wgpu_init(const char *title, long long w, long long h) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return 1;
    g_win = SDL_CreateWindow(title ? title : "wgpu",
                             SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                             (int)w, (int)h,
                             SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!g_win) return 2;
    g_ren = SDL_CreateRenderer(g_win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!g_ren) g_ren = SDL_CreateRenderer(g_win, -1, SDL_RENDERER_SOFTWARE);
    return g_ren ? 0 : 3;
}

long long wgpu_poll_quit(void) {
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_QUIT) return 1;
        if (ev.type == SDL_KEYDOWN && ev.key.keysym.sym == SDLK_ESCAPE) return 1;
    }
    return 0;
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
