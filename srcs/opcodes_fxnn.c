/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   opcodes_fxnn.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jesuserr <jesuserr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 20:38:53 by jesuserr          #+#    #+#             */
/*   Updated: 2026/12/08 19:30:26 by jesuserr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "chip8.h"

// Checks whether I plus an indexed operand would leave CHIP-8 RAM.
// Reports the overflow and stops execution when the destination is invalid.
bool	index_overflow(t_data *data, uint8_t x, char *opcode_name)
{
	if (data->chip8.index_register + x >= RAM_SIZE)
	{
		ft_printf("Memory overflow at PC=0x%X (%s)\n", \
			data->chip8.program_counter - OPCODE_SIZE, opcode_name);
		data->running = false;
		return (true);
	}
	return (false);
}

// Stores the hundreds, tens, and units digits of Vx at address I.
void	opcode_fx33(t_data *data)
{
	uint8_t	value;

	DEBUG_LOG(data, "Fx33 - LD B, Vx");
	if (index_overflow(data, OPCODE_SIZE, "Fx33"))
		return ;
	value = data->chip8.registers[data->opcode_x];
	data->chip8.memory[data->chip8.index_register] = value / 100;
	data->chip8.memory[data->chip8.index_register + 1] = (value / 10) % 10;
	data->chip8.memory[data->chip8.index_register + OPCODE_SIZE] = value % 10;
}

// Transfers registers V0 through Vx to or from memory starting at address I,
// or loads the delay timer from Vx for the Fx15 variant.
void	opcode_fxn5(t_data *data)
{
	uint8_t	x, i;

	x = data->opcode_x;
	if (data->opcode_nn == 0x55)
	{
		DEBUG_LOG(data, "Fx55 - LD [I], Vx");
		if (index_overflow(data, x, "Fx55"))
			return ;
		for (i = 0; i <= x; i++)
			data->chip8.memory[data->chip8.index_register + i] = \
				data->chip8.registers[i];
		data->chip8.index_register += x + 1;
		data->chip8.index_register &= 0x0FFF;
	}
	else if (data->opcode_nn == 0x65)
	{
		DEBUG_LOG(data, "Fx65 - LD Vx, [I]");
		if (index_overflow(data, x, "Fx65"))
			return ;
		for (i = 0; i <= x; i++)
			data->chip8.registers[i] = \
				data->chip8.memory[data->chip8.index_register + i];
		data->chip8.index_register += x + 1;
		data->chip8.index_register &= 0x0FFF;
	}
	else if (data->opcode_nn == 0x15)
	{
		DEBUG_LOG(data, "Fx15 - LD DT, Vx");
		data->chip8.delay_timer = data->chip8.registers[x];
	}
}

// Copies the current delay timer value into Vx without changing the timer.
void	opcode_fx07(t_data *data)
{
	DEBUG_LOG(data, "Fx07 - LD Vx, DT");
	data->chip8.registers[data->opcode_x] = data->chip8.delay_timer;
}

// Copies the value of Vx into the sound timer for the next timer tick.
void	opcode_fx18(t_data *data)
{
	DEBUG_LOG(data, "Fx18 - LD ST, Vx");
	data->chip8.sound_timer = data->chip8.registers[data->opcode_x];
}

// Sets I to the font sprite address for the hexadecimal digit stored in Vx.
void	opcode_fx29(t_data *data)
{
	uint8_t	value;

	DEBUG_LOG(data, "Fx29 - LD F, Vx");
	value = data->chip8.registers[data->opcode_x] & 0x0F;
	data->chip8.index_register = FONTSET_START_ADDRESS + value * 5;
}

// Waits for a pressed key to be released, then stores its value in Vx.
// Re-executes the opcode until a key press and release are both detected.
void	opcode_fx0a(t_data *data)
{
	uint8_t	i;

	DEBUG_LOG(data, "Fx0A - LD Vx, K");
	for (i = 0; i < 16; i++)
	{
		if (data->chip8.keypad[i] && data->key_latched == 0)
			data->key_latched = i + 1;
		else if (data->chip8.keypad[i] == 0 && data->key_latched == i + 1)
		{
			data->chip8.registers[data->opcode_x] = i;
			data->key_latched = 0;
			return ;
		}
	}
	data->chip8.program_counter -= OPCODE_SIZE;
}

// Adds Vx to I and keeps the result within the 12-bit address range.
void	opcode_fx1e(t_data *data)
{
	DEBUG_LOG(data, "Fx1E - ADD I, Vx");
	data->chip8.index_register += data->chip8.registers[data->opcode_x];
	data->chip8.index_register &= 0x0FFF;
}
