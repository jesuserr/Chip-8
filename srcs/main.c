/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jesuserr <jesuserr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 19:30:43 by jesuserr          #+#    #+#             */
/*   Updated: 2026/11/29 20:52:55 by jesuserr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "chip8.h"

static void	init_chip8(t_chip8 *chip8)
{
	ft_bzero(chip8, sizeof(t_chip8));
	chip8->program_counter = START_ADDRESS;
	ft_memcpy(chip8->memory + FONTSET_START_ADDRESS, g_font_data, FONTSET_SIZE);
	srand(time(NULL));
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
	if (!init_window(&data))
	{
		destroy_window(&data);
		return (EXIT_FAILURE);
	}
	data.next_us = SDL_GetTicks64() * TO_MICROSECS;
	while (data.running)
	{
		process_input_events(&data);
		if (!data.emu_paused)
		{
			update_timers(&data);
			for (i = 0; i < INSTRUCTION_PER_SEC / TIMER_FREQUENCY; i++)
				instruction_cycle(&data);
		}
		render_display(&data);
		wait_next_tick(&data);
	}
	destroy_window(&data);
	return (EXIT_SUCCESS);
}
