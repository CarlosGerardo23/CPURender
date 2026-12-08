#include <stdio.h>
#include <stdint.h>
#include <SDL.h>
#include <stdbool.h>

#include "renderer.h"
#include "window.h"
#include "raw_sprite.h"
#include "camera.h"
#include "point_cube.h"
#include "vector.h"
#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif
bool is_running;
PointCube point_cube;
Camera camera;
int previous_frame_time = 0;

void process_input()
{
	SDL_Event event;
	SDL_PollEvent(&event);

	switch (event.type)
	{
	case SDL_QUIT:
		is_running = false;
		break;
	case SDL_KEYDOWN:
		if (event.key.keysym.sym == SDLK_ESCAPE)
		{
			is_running = false;
			break;
		}
	default:
		break;
	}
}

void update(void)
{
	int time_to_wait = FRAME_TARGET_TIME - (SDL_GetTicks() - previous_frame_time);

	if(time_to_wait > 0 && time_to_wait <= FRAME_TARGET_TIME)
	{
		SDL_Delay(time_to_wait);
	}
	previous_frame_time = SDL_GetTicks();
	// TO DO:
	update_point_cube(&point_cube, &camera);
}
void render(void)
{
	clear_color_buffer(0xFF000000, window_width, window_height);
	draw_grid(color_buffer, window_width, window_height, 15, 0x40404040);
	draw_point_cube(&point_cube, &color_buffer, window_width, window_height);
	render_color_buffer(window_width);
	SDL_RenderPresent(renderer);
}
void game_loop(void)
{
	process_input();
	update();
	render();
}
bool initialize()
{
	bool result = false;

	result = initialize_window();
	result = initialize_renderer(window);
	return result;
}

void destroy(void)
{
	destroy_renderer();
	destroy_window();
	SDL_Quit();
}

void setup_objects()
{
	init_camera(&camera);
	init_point_cube(&point_cube);
}

int main(int argc, char *args[])
{
	is_running = initialize();
	setup_texture(window_width, window_height);
	setup_objects();

#ifdef __EMSCRIPTEN__
	emscripten_set_main_loop(game_loop, 0, 1);
#else
	while (is_running)
	{
		game_loop();
	}
#endif
	destroy();
	return 0;
}
