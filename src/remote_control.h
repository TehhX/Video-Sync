#ifndef REMOTE_CONTROL_H
#define REMOTE_CONTROL_H

#include <stddef.h>

#ifdef _REMOTE_CONTROL_INTERNAL
    #include <stdint.h>
    typedef uint32_t position_t;

    #define SLEEP_MS 15

    #define HANDSHAKE_INITIATE "Video-Sync"
    #define HANDSHAKE_ANSWER   "Video-Sync-Accept"

    #define READ_CLOSED 0
    #define READ_EMPTY ((ssize_t) -1)

    #define MESSAGE_SIZE (sizeof(position_t) + sizeof(local_player_status_t))
#endif

extern int remote_control_host_loop(size_t port);

extern int remote_control_client_loop(const char *ipstr, size_t port, size_t key);

#endif // REMOTE_CONTROL_H
