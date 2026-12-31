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

int local_player_controls_playpause()
{
    return system("playerctl play-pause");
}

int local_player_controls_seek(const size_t seek_seconds)
{
    char cmdbuf[64] = "playerctl position ";
    sprintf(cmdbuf + 19, "%zu", seek_seconds);

    return system(cmdbuf);
}

size_t local_player_controls_time()
{
    FILE *const playerctl_command_stream = popen("playerctl position", "r");
    if (!playerctl_command_stream)
    {
        return SIZE_MAX;
    }

    size_t position;
    fscanf(playerctl_command_stream, "%zu", &position);

    if (fclose(playerctl_command_stream))
    {
        return SIZE_MAX;
    }

    return position;
}
