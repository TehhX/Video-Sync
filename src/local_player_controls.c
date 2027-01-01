#include "local_player_controls.h"

#include <stdlib.h>
#include <stdio.h>

int local_player_controls_test()
{
    return system("playerctl -v &> /dev/null");
}

static int local_player_controls_play()
{
    return system("playerctl play");
}

static int local_player_controls_pause()
{
    return system("playerctl pause");
}

int local_player_controls_set_status(const local_player_status_t new_status)
{
    switch (new_status)
    {
        break; case player_status_stopped:
        {
            return 1;
        }
        break; case player_status_error:
        {
            return 1;
        }
        break; case player_status_paused:
        {
            return local_player_controls_pause();
        }
        break; case player_status_playing:
        {
            return local_player_controls_play();
        }
        break; default:
        {
            return 2;
        }
    }
}

int local_player_controls_seek(const local_player_time_t local_player_time)
{
    char cmdbuf[32] = "playerctl position ";
    sprintf(cmdbuf + 19, local_player_time_s, local_player_time);

    return system(cmdbuf);
}

local_player_time_t local_player_controls_time()
{
    FILE *const playerctl_command_stream = popen("playerctl position 2> /dev/null", "r");
    if (!playerctl_command_stream)
    {
        return local_player_time_err;
    }

    local_player_time_t position;
    fscanf(playerctl_command_stream, local_player_time_s, &position);

    return position;
}

local_player_status_t local_player_controls_status()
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
