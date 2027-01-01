#ifndef LOCAL_PLAYER_CONTROLS_H
#define LOCAL_PLAYER_CONTROLS_H

#include <stddef.h>
#include <stdint.h>

// Returns 0 if local media control software is installed
extern int local_player_controls_test();

// Plays the currently focused media. Returns 0 if success
extern int local_player_controls_play();

// Pauses the currently focused media. Returns 0 if success
extern int local_player_controls_pause();

// Seeks to a position in seconds `seek_seconds` of the currently focused media. Returns 0 if success
extern int local_player_controls_seek(size_t seek_seconds);

// Gets the current position of the currently focused media in seconds. Returns SIZE_MAX if failure
extern size_t local_player_controls_time();

enum player_status
{
    player_status_stopped,
    player_status_error,
    player_status_paused,
    player_status_playing
};

// Returns the status of the currently focused media
extern enum player_status local_player_controls_status();

#endif // LOCAL_PLAYER_CONTROLS_H
