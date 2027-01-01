#ifndef REMOTE_CONTROL_H
#define REMOTE_CONTROL_H

#include <stddef.h>

#ifdef _REMOTE_CONTROL_INTERNAL
    #define SLEEP_MS 50

    #define HANDSHAKE_INITIATE "Video-Sync"
    #define HANDSHAKE_ANSWER   "Video-Sync-Accept"

    #define SEND_PAUSE "P"
    #define CEND_PAUSE SEND_PAUSE[0]

    #define  SEND_PLAY "R"
    #define  CEND_PLAY SEND_PLAY[0]
#endif

extern int remote_control_host_loop(size_t port);

extern int remote_control_client_loop(const char *ipstr, size_t port, size_t key);

#endif // REMOTE_CONTROL_H
