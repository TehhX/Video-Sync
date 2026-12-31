#ifndef REMOTE_CONTROL_H
#define REMOTE_CONTROL_H

#include <stddef.h>

#ifdef _REMOTE_CONTROL_INTERNAL
    #define HANDSHAKE "Video-Sync-Client"
#endif

extern int remote_control_host_loop(size_t port);

extern int remote_control_client_loop(const char *ipstr, size_t port, size_t key);

#endif // REMOTE_CONTROL_H
