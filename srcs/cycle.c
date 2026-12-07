/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cycle.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jesuserr <jesuserr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 17:01:28 by jesuserr          #+#    #+#             */
/*   Updated: 2026/12/07 00:58:18 by jesuserr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "chip8.h"

static bool	fetch(t_data *data);
static void	decode(t_data *data);
static const t_opcode_func	g_opcodes[16] = {
	opcode_0, opcode_1, opcode_2, opcode_3, opcode_4, opcode_5,
	opcode_6, opcode_7, opcode_8, opcode_9, opcode_a, opcode_b,
	opcode_c, opcode_d, opcode_e, opcode_f};

// Updates playback from the current sound timer and pause state, then
// decrements the delay and sound timers once per timer tick.
void	update_timers(t_data *data)
{
	if (data->chip8.delay_timer > 0)
		data->chip8.delay_timer--;
	audio_update(data);
	if (data->chip8.sound_timer > 0)
		data->chip8.sound_timer--;
}

// Fetches the next two-byte opcode and advances the program counter.
// Stops execution when the program counter would leave valid RAM.
static bool	fetch(t_data *data)
{
	if (data->chip8.program_counter > RAM_SIZE - OPCODE_SIZE)
	{
		ft_printf("Memory overflow at PC=0x%X\n", data->chip8.program_counter);
		data->running = false;
		return (false);
	}
	data->opcode = data->chip8.memory[data->chip8.program_counter++] << 8;
	data->opcode |= data->chip8.memory[data->chip8.program_counter++];
	return (true);
}

// Extracts the opcode fields used to address registers and operands.
static void	decode(t_data *data)
{
	data->opcode_x = (data->opcode & 0x0F00) >> 8;
	data->opcode_y = (data->opcode & 0x00F0) >> 4;
	data->opcode_n = data->opcode & 0x000F;
	data->opcode_nn = data->opcode & 0x00FF;
	data->opcode_nnn = data->opcode & 0x0FFF;
}

// Waits until the next timer tick and resynchronizes after a late tick.
void	wait_next_tick(t_data *data)
{
	data->next_us += 1000000 / TIMER_FREQUENCY;
	data->current_us = SDL_GetTicks64() * TO_MICROSECS;
	if (data->current_us < data->next_us)
		SDL_Delay((data->next_us - data->current_us) / TO_MILLISECS);
	else
		data->next_us = data->current_us;
}

// Fetches, decodes, and executes one CHIP-8 instruction.
void	instruction_cycle(t_data *data)
{
	if (!fetch(data))
		return ;
	decode(data);
	g_opcodes[data->opcode >> 12](data);
}
