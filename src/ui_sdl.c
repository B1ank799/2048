#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "ui_sdl.h"
#include "map.h"

#define TILE_SIZE 100
#define TILE_GAP 10
#define BOARD_X 30
#define BOARD_Y 100
#define FONT_RELATIVE_PATH "assets/fonts/NotoSans-Regular.ttf"

static TTF_Font *load_font(void)
{
    char *base_path = SDL_GetBasePath();
    if (base_path == NULL) {
        fprintf(stderr, "获取程序目录失败: %s\n", SDL_GetError());
        return NULL;
    }

    size_t path_size = strlen(base_path) + strlen(FONT_RELATIVE_PATH) + 1;
    char *font_path = malloc(path_size);
    if (font_path == NULL) {
        fprintf(stderr, "分配字体路径内存失败\n");
        SDL_free(base_path);
        return NULL;
    }

    snprintf(font_path, path_size, "%s%s", base_path, FONT_RELATIVE_PATH);

    TTF_Font *font = TTF_OpenFont(font_path, 48);
    if (font == NULL) {
        fprintf(stderr, "加载字体失败 (%s): %s\n", font_path, TTF_GetError());
    }

    free(font_path);
    SDL_free(base_path);
    return font;
}

static void draw_text(
    SDL_Renderer *renderer,
    TTF_Font *font,
    const char *text,
    SDL_Rect area,
    SDL_Color color
)
{
    SDL_Surface *surface =
        TTF_RenderUTF8_Blended(font, text, color);

    if (surface == NULL) {
        fprintf(stderr, "渲染文字失败: %s\n", TTF_GetError());
        return;
    }

    SDL_Texture *texture =
        SDL_CreateTextureFromSurface(renderer, surface);

    SDL_FreeSurface(surface);

    if (texture == NULL) {
        fprintf(stderr, "创建文字纹理失败: %s\n", SDL_GetError());
        return;
    }

    int text_width;
    int text_height;

    SDL_QueryTexture(
        texture,
        NULL,
        NULL,
        &text_width,
        &text_height
    );

    SDL_Rect destination = {
        area.x + (area.w - text_width) / 2,
        area.y + (area.h - text_height) / 2,
        text_width,
        text_height
    };

    SDL_RenderCopy(renderer, texture, NULL, &destination);
    SDL_DestroyTexture(texture);
}

static SDL_Color get_tile_color(int value)
{
    switch (value) {
        case 2:    return (SDL_Color){238, 228, 218, 255};
        case 4:    return (SDL_Color){237, 224, 200, 255};
        case 8:    return (SDL_Color){242, 177, 121, 255};
        case 16:   return (SDL_Color){245, 149,  99, 255};
        case 32:   return (SDL_Color){246, 124,  95, 255};
        case 64:   return (SDL_Color){246,  94,  59, 255};
        case 128:  return (SDL_Color){237, 207, 114, 255};
        case 256:  return (SDL_Color){237, 204,  97, 255};
        case 512:  return (SDL_Color){237, 200,  80, 255};
        case 1024: return (SDL_Color){237, 197,  63, 255};
        case 2048: return (SDL_Color){237, 194,  46, 255};
        default:   return (SDL_Color){205, 193, 180, 255};
    }
}

static SDL_Color get_number_color(int value)
{
    if (value <= 4) {
        return (SDL_Color){119, 110, 101, 255};
    }

    return (SDL_Color){249, 246, 242, 255};
}

static int get_number_font_size(int value)
{
    if (value >= 1000) {
        return 32;
    }
    if (value >= 100) {
        return 38;
    }

    return 48;
}

static void draw_number(
    SDL_Renderer *renderer,
    TTF_Font *font,
    int number,
    SDL_Rect tile
)
{
    char text[16];
    SDL_Color color = get_number_color(number);
    TTF_SetFontSize(font, get_number_font_size(number));
    snprintf(text, sizeof(text), "%d", number);
    draw_text(renderer, font, text, tile, color);
}

static void draw_scoreboard(SDL_Renderer *renderer, TTF_Font *font)
{
    char text[32];
    SDL_Rect area = {BOARD_X, 20, 540, 60};
    SDL_Color color = {230, 230, 230, 255};

    TTF_SetFontSize(font, 48);
    snprintf(text, sizeof(text), "SCORE: %d", get_score());
    draw_text(renderer, font, text, area, color);
}

static void draw_board(SDL_Renderer *renderer, TTF_Font *font)
{
    const int board_size =
        MAP_SIZE * TILE_SIZE + (MAP_SIZE - 1) * TILE_GAP;

    SDL_Rect board = {
        BOARD_X,
        BOARD_Y,
        board_size,
        board_size
    };

    SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
    SDL_RenderFillRect(renderer, &board);

    for (int row = 0; row < MAP_SIZE; row++) {
        for (int col = 0; col < MAP_SIZE; col++) {
            int value = map[row][col];
            SDL_Color color = get_tile_color(value);
            SDL_Rect tile = {
                BOARD_X + col * (TILE_SIZE + TILE_GAP),
                BOARD_Y + row * (TILE_SIZE + TILE_GAP),
                TILE_SIZE,
                TILE_SIZE
            };

            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
            SDL_RenderFillRect(renderer, &tile);

            if (value != 0) {
                draw_number(renderer, font, value, tile);
            }
        }
    }
}

static bool handle_move_key(SDL_Keycode key)
{
    switch (key) {
        case SDLK_UP:
        case SDLK_w:
            return move_up();

        case SDLK_DOWN:
        case SDLK_s:
            return move_down();

        case SDLK_LEFT:
        case SDLK_a:
            return move_left();

        case SDLK_RIGHT:
        case SDLK_d:
            return move_right();

        default:
            return false;
    }
}

int ui_run(void){
    if(SDL_Init(SDL_INIT_VIDEO)){
        fprintf(stderr,"SDL_Init失败:%s\n",SDL_GetError());
        return 1;
    }

    if (TTF_Init() != 0) {
        fprintf(stderr, "TTF_Init失败: %s\n", TTF_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "2048",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        600,
        700,
        SDL_WINDOW_SHOWN
    );

    if(window == NULL){
        fprintf(stderr,"窗口创建失败:%s\n",SDL_GetError());
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer * renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED
    );

    if(renderer == NULL){
        fprintf(stderr,"渲染器创建失败:%s\n",SDL_GetError());
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    TTF_Font *font = load_font();
    if (font == NULL) {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    add_random_tile();
    add_random_tile();

    bool running = true;
    bool game_over = false;
    SDL_Event event;
    while(running){
        while (SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT){
                running = false;
            } else if (event.type == SDL_KEYDOWN && !event.key.repeat) {
                if (event.key.keysym.sym == SDLK_ESCAPE ||
                    event.key.keysym.sym == SDLK_q) {
                    running = false;
                } else if (!game_over) {
                    bool moved = handle_move_key(event.key.keysym.sym);

                    if (moved) {
                        add_random_tile();
                    }

                    if (!can_move()) {
                        game_over = true;
                        SDL_SetWindowTitle(window, "2048 - Game Over");
                    }
                }
            }
        }

        SDL_SetRenderDrawColor(renderer,40,40,40,255);
        SDL_RenderClear(renderer);
        draw_scoreboard(renderer, font);
        draw_board(renderer, font);
        SDL_RenderPresent(renderer);

        SDL_Delay(16);
    }

    TTF_CloseFont(font);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();
    return 0;
}

