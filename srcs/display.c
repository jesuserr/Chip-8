/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jesuserr <jesuserr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 12:43:15 by jesuserr          #+#    #+#             */
/*   Updated: 2026/12/07 18:07:34 by jesuserr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "chip8.h"

static void	render_strings(t_data *data);

// Initializes SDL video and creates a centered borderless window with a
// renderer. Dimensions are based on the display size and scale factor. Returns
// false on SDL errors and must be called before rendering.
bool	init_window(t_data *data)
{
	int	width, height;

	if (SDL_Init(SDL_INIT_VIDEO) != 0)
		return (ft_printf("SDL Video Init Error: %s\n", SDL_GetError()), false);
	width = (DISPLAY_WIDTH + 2) * PIXEL_SIZE;
	height = (DISPLAY_HEIGHT + 2) * PIXEL_SIZE;
	data->sdl.window = SDL_CreateWindow(NULL, SDL_WINDOWPOS_CENTERED, \
		SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_BORDERLESS);
	if (data->sdl.window == NULL)
		return (ft_printf("SDL Create Window Error: %s\n", SDL_GetError()), \
			false);
	data->sdl.renderer = SDL_CreateRenderer(data->sdl.window, -1, 0);
	if (data->sdl.renderer == NULL)
		return (ft_printf("SDL Create Renderer Error: %s\n", SDL_GetError()), \
			false);
	return (true);
}

// Renders the control hints and the paused or muted status indicators using
// SDL2_gfx stringColor.
static void	render_strings(t_data *data)
{
	uint16_t	bottom_line;

	bottom_line = PIXEL_SIZE * (1 + DISPLAY_HEIGHT);
	stringColor(data->sdl.renderer, PIXEL_SIZE, bottom_line, \
	"'Space or P' to pause - 'M' to toggle sound - " \
	"'+'/'-' to adjust speed - '0' to reset speed", RGBA_WHITE);
	if (data->emu_paused)
		stringColor(data->sdl.renderer, DISPLAY_WIDTH / 2 * PIXEL_SIZE, \
		DISPLAY_HEIGHT / 2 * PIXEL_SIZE, "Paused", RGBA_WHITE);
	if (data->muted_audio)
		stringColor(data->sdl.renderer, PIXEL_SIZE, PIXEL_SIZE / 4, \
		"Muted", RGBA_WHITE);
}

// Renders the complete display by clearing screen, drawing all pixels in a grid
// and overlaying text information. Each pixel is scaled by PIXEL_SIZE with
// 1-pixel spacing. Calls render_strings and SDL_RenderPresent to update the
// screen buffer.
void	render_display(t_data *data)
{
	SDL_Rect	rect;
	uint8_t		pixel, x, y;

	SDL_SetRenderDrawColor(data->sdl.renderer, 0, 10, 0, 255);
	SDL_RenderClear(data->sdl.renderer);
	rect.w = PIXEL_SIZE - 1;
	rect.h = PIXEL_SIZE - 1;
	for (y = 0; y < DISPLAY_HEIGHT; y++)
	{
		for (x = 0; x < DISPLAY_WIDTH; x++)
		{
			rect.x = PIXEL_SIZE * (x + 1);
			rect.y = PIXEL_SIZE * (y + 1);
			pixel = data->chip8.display[y * DISPLAY_WIDTH + x];
			if (pixel == 0x00)
				SDL_SetRenderDrawColor(data->sdl.renderer, 10, 30, 10, 255);
			else
				SDL_SetRenderDrawColor(data->sdl.renderer, 51, 255, 51, 255);
			SDL_RenderFillRect(data->sdl.renderer, &rect);
		}
	}
	render_strings(data);
	SDL_RenderPresent(data->sdl.renderer);
}
