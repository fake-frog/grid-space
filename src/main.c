#include "base/include.h"
#include "math.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>

#define WIDTH 1920
#define HEIGHT 1080
#define PI 3.14159265358979323846f

#define FOV_DEG 120.0f
#define FOCAL_LEN ((WIDTH / 2.0f) / tanf((FOV_DEG * PI / 180.0f) / 2.0f))

typedef struct {
  float x, y;
  float size;
} Cube;

typedef struct {
  SDL_Renderer *ren;
  SDL_Window *win;
  SDL_FPoint *points;
  u32 point_count;
  bool running;
} RenderContext;

typedef struct {
  float x, y, z;
  float sx, sy;
} point_3d;

void calc_point(point_3d *point) {
  point->sx = ((point->x / point->z) * FOCAL_LEN) + (float)WIDTH / 2;
  point->sy = ((point->y / point->z) * FOCAL_LEN) + (float)HEIGHT / 2;
}

void render_cube(RenderContext context, float base_x, float base_y,
                 float base_z, float size) {

  point_3d points[8];

  points[0] = (point_3d){base_x, base_y, base_z, 0, 0};
  points[1] = (point_3d){base_x, base_y, base_z + size, 0, 0};
  points[2] = (point_3d){base_x + size, base_y, base_z + size, 0, 0};
  points[3] = (point_3d){base_x + size, base_y, base_z, 0, 0};

  points[4] = (point_3d){base_x, base_y + size, base_z, 0, 0};
  points[5] = (point_3d){base_x, base_y + size, base_z + size, 0, 0};
  points[6] = (point_3d){base_x + size, base_y + size, base_z + size, 0, 0};
  points[7] = (point_3d){base_x + size, base_y + size, base_z, 0, 0};

  for (int i = 0; i < 8; i++) {
    calc_point(&points[i]);
  }
  // clang-format off
  // bottom half
  SDL_RenderLine(context.ren, points[0].sx, points[0].sy, points[1].sx, points[1].sy);
  SDL_RenderLine(context.ren, points[1].sx, points[1].sy, points[2].sx, points[2].sy);
  SDL_RenderLine(context.ren, points[2].sx, points[2].sy, points[3].sx, points[3].sy);
  SDL_RenderLine(context.ren, points[3].sx, points[3].sy, points[0].sx, points[0].sy);
  //top half
  SDL_RenderLine(context.ren, points[4].sx, points[4].sy, points[5].sx, points[5].sy);
  SDL_RenderLine(context.ren, points[5].sx, points[5].sy, points[6].sx, points[6].sy);
  SDL_RenderLine(context.ren, points[6].sx, points[6].sy, points[7].sx, points[7].sy);
  SDL_RenderLine(context.ren, points[7].sx, points[7].sy, points[4].sx, points[4].sy);
  // between
  SDL_RenderLine(context.ren, points[0].sx, points[0].sy, points[4].sx, points[4].sy);
  SDL_RenderLine(context.ren, points[1].sx, points[1].sy, points[5].sx, points[5].sy);
  SDL_RenderLine(context.ren, points[2].sx, points[2].sy, points[6].sx, points[6].sy);
  SDL_RenderLine(context.ren, points[3].sx, points[3].sy, points[7].sx, points[7].sy);
  // clang-format on
}

RenderContext create_render_context(u32 win_width, u32 win_height,
                                    size_t init_point_capacity) {

  SDL_Window *win = SDL_CreateWindow("Window", win_width, win_height, 0);
  SDL_Renderer *ren = SDL_CreateRenderer(win, NULL);

  RenderContext new_context = {0};

  new_context.ren = ren;
  new_context.win = win;
  new_context.points = malloc(init_point_capacity * sizeof(SDL_FPoint));

  return new_context;
}

void destroy_render_context(RenderContext context) {
  SDL_DestroyRenderer(context.ren);
  SDL_DestroyWindow(context.win);
  free(context.points);
}

int main(void) {
  SDL_Init(SDL_INIT_VIDEO);
  SDL_Event e;

  RenderContext context = create_render_context(WIDTH, HEIGHT, 1000);
  context.running = true;
  while (context.running) {
    while (SDL_PollEvent(&e))
      if (e.type == SDL_EVENT_QUIT)
        context.running = false;

    SDL_SetRenderDrawColor(context.ren, 30, 30, 40, 255);
    SDL_RenderClear(context.ren);
    SDL_SetRenderDrawColor(context.ren, 255, 100, 50, 255);
    /*
    // draw stuff here

    SDL_FRect rect = {100, 100, 200, 150};

    //    SDL_RenderFillRect(context.ren, &rect); __read
    SDL_RenderRect(context.ren, &rect);
    */
    render_cube(context, -2, -2, 5, 5);
    SDL_RenderPresent(context.ren);
  }

  destroy_render_context(context);
  SDL_Quit();
  return 0;
}
