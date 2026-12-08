#include "chip8.h"

void	debug_print_opcode(t_data *data)
{
	printf("Opcode: 0x%X\n", data->opcode);
	printf("X: %d, Y: %d, N: %d, NN: %d, NNN: %d\n",
		data->opcode_x, data->opcode_y, data->opcode_n,
		data->opcode_nn, data->opcode_nnn);
	printf("PC: 0x%X, I: 0x%X\n", data->chip8.program_counter, \
		data->chip8.index_register);
	printf("Registers: ");
	printf("[");
	for (int i = 0; i < 16; i++)
	{
		printf("0x%X", data->chip8.registers[i]);
		if (i < 15)
			printf(", ");
	}
	printf("]\n\n");
}
