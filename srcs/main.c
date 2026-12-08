/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jesuserr <jesuserr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 19:30:43 by jesuserr          #+#    #+#             */
/*   Updated: 2026/12/08 18:22:43 by jesuserr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "chip8.h"

static void	init_chip8(t_chip8 *chip8);
static void	destroy_window_and_audio(t_data *data);
static bool	init_window_and_audio(t_data *data);

// Initializes the CHIP-8 state, program counter, and built-in font data.
static void	init_chip8(t_chip8 *chip8)
{
	ft_bzero(chip8, sizeof(t_chip8));
	chip8->program_counter = START_ADDRESS;
	ft_memcpy(chip8->memory + FONTSET_START_ADDRESS, g_font_data, FONTSET_SIZE);
	srand(time(NULL));
}

// Cleans up SDL resources by closing audio, destroying the renderer and window,
// then quitting SDL. Should be called during program cleanup to prevent memory
// leaks (even so, SDL library has several leaks at exit).
static void	destroy_window_and_audio(t_data *data)
{
	if (data->audio.audio_device)
		SDL_CloseAudioDevice(data->audio.audio_device);
	if (data->sdl.renderer)
		SDL_DestroyRenderer(data->sdl.renderer);
	if (data->sdl.window)
		SDL_DestroyWindow(data->sdl.window);
	SDL_Quit();
}

// Initializes SDL video and audio together, cleaning up partial setup on
// failure.
static bool	init_window_and_audio(t_data *data)
{
	if (!init_window(data) || !init_audio(data))
	{
		destroy_window_and_audio(data);
		return (false);
	}
	return (true);
}

/*
** -.-'-.-'-.-'-.-'-.-'-.-'-.-'-.-'-.-'-.-'-.-'-.-'-.-'-.-'-.-'-.-'-.-'-.-'-.-'-
**                              MAIN FUNCTION
*/
int	main(int argc, char **argv)
{
	t_data		data;
	uint16_t	i;

	ft_bzero(&data, sizeof(t_data));
	init_chip8(&data.chip8);
	parse_arguments(argc, argv, &data);
	if (!init_window_and_audio(&data))
		return (EXIT_FAILURE);
	data.next_us = SDL_GetTicks64() * TO_MICROSECS;
	while (data.running)
	{
		process_input_events(&data);
		if (!data.emu_paused)
		{
			update_timers(&data);
			for (i = 0; i < data.ips / TIMER_FREQUENCY; i++)
				instruction_cycle(&data);
		}
		render_display(&data);
		wait_next_tick(&data);
	}
	destroy_window_and_audio(&data);
	return (EXIT_SUCCESS);
}
