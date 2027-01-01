#ifndef LOCAL_PLAYER_CONTROLS_H
#define LOCAL_PLAYER_CONTROLS_H

#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <limits.h>

typedef uint32_t local_player_time_t;
#define local_player_time_err UINT32_MAX
#define local_player_time_s "%" PRIu32

// These also correspond to characters used in status messages
typedef uint8_t local_player_status_t;
#define player_status_stopped ((uint8_t) 'H')
#define player_status_error   ((uint8_t) 'E')
#define player_status_paused  ((uint8_t) 'P')
#define player_status_playing ((uint8_t) 'R')

// Returns 0 if local media control software is installed
extern int local_player_controls_test();

// Sets the status of the currently focused media. Returns 0 if success, 1 if couldn't perform, 2 if improper character
extern int local_player_controls_set_status(local_player_status_t new_status);

// Seeks to a position in seconds `seek_seconds` of the currently focused media. Returns 0 if success
extern int local_player_controls_seek(local_player_time_t seek_seconds);

// Gets the current position of the currently focused media in seconds. Returns local_player_time_err if failure
extern local_player_time_t local_player_controls_time();

// Returns the status of the currently focused media
extern local_player_status_t local_player_controls_status();

#endif // LOCAL_PLAYER_CONTROLS_H
