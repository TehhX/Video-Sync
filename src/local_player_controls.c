#include "local_player_controls.h"

#include <stdlib.h>
#include <stdio.h>

int local_player_controls_test()
{
    return system("playerctl -v &> /dev/null");
}

int local_player_controls_play()
{
    return system("playerctl play");
}

int local_player_controls_pause()
{
    return system("playerctl pause");
}

int local_player_controls_seek(const size_t seek_seconds)
{
    char cmdbuf[64] = "playerctl position ";
    sprintf(cmdbuf + 19, "%zu", seek_seconds);

    return system(cmdbuf);
}

size_t local_player_controls_time()
{
    FILE *const playerctl_command_stream = popen("playerctl position 2> /dev/null", "r");
    if (!playerctl_command_stream)
    {
        return SIZE_MAX;
    }

    size_t position;
    fscanf(playerctl_command_stream, "%zu", &position);

    return position;
}

enum player_status local_player_controls_status()
{
    FILE *const playerctl_command_stream = popen("playerctl status 2> /dev/null", "r");
    if (!playerctl_command_stream)
    {
        return player_status_error;
    }

    char status_buf[2];
    fread(status_buf, 2, 1, playerctl_command_stream);

    if (status_buf[0] == 'S')
    {
        return player_status_stopped;
    }
    else if (status_buf[0] == 'P')
    {
        if (status_buf[1] == 'a')
        {
            return player_status_paused;
        }
        else if (status_buf[1] == 'l')
        {
            return player_status_playing;
        }
        else
        {
            return player_status_error;
        }
    }
    else
    {
        return player_status_error;
    }
}
