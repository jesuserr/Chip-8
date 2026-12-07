/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jesuserr <jesuserr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 20:39:14 by jesuserr          #+#    #+#             */
/*   Updated: 2026/12/07 16:22:17 by jesuserr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "chip8.h"

static void	audio_callback(void *userdata, Uint8 *stream, int len);

// Initializes SDL audio and opens the default playback device with the beep
// callback. Returns false if subsystem or device initialization fails.
bool	init_audio(t_data *data)
{
	SDL_AudioSpec	desired;

	if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0)
		return (ft_printf("SDL Init Audio Error: %s\n", SDL_GetError()), false);
	SDL_zero(desired);
	desired.freq = SAMPLE_RATE;
	desired.format = AUDIO_S16SYS;
	desired.channels = 1;
	desired.samples = 512;
	desired.callback = audio_callback;
	desired.userdata = &data->audio;
	data->audio.phase = 0.0f;
	data->audio.audio_device = SDL_OpenAudioDevice(NULL, 0, &desired, NULL, 0);
	if (data->audio.audio_device == 0)
		return (ft_printf("SDL Open Audio Device Error: %s\n", \
		SDL_GetError()), false);
	return (true);
}

// Fills SDL's buffer with the next samples of a square-wave beep, preserving
// the waveform phase between callback calls.
static void	audio_callback(void *userdata, Uint8 *stream, int len)
{
	t_sdl_audio	*audio;
	int16_t		*buffer;
	int			count, i;

	audio = (t_sdl_audio *)userdata;
	buffer = (int16_t *)stream;
	count = len / sizeof(int16_t);
	i = 0;
	while (i < count)
	{
		if (audio->phase < 0.5)
			buffer[i] = BEEP_VOLUME;
		else
			buffer[i] = -BEEP_VOLUME;
		audio->phase += (float)BEEP_FREQ / SAMPLE_RATE;
		if (audio->phase >= 1.0)
			audio->phase -= 1.0;
		i++;
	}
}

// Plays while the sound timer is active, emulation is unpaused, and audio is
// unmuted. Changes the SDL device state only when playback needs to change.
void	audio_update(t_data *data)
{
	bool	should_play;

	should_play = false;
	if (data->chip8.sound_timer > 0 && !data->emu_paused && !data->muted_audio)
		should_play = true;
	if (should_play != data->audio.playing)
	{
		SDL_PauseAudioDevice(data->audio.audio_device, !should_play);
		data->audio.playing = should_play;
	}
}
