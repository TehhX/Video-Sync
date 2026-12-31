#include "local_player_controls.h"

#include <stdlib.h>
#include <stdio.h>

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
