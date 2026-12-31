#define _REMOTE_CONTROL_INTERNAL
#include "remote_control.h"

#include "common.h"

#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdint.h>
#include <errno.h>
#include <string.h>
#include <sys/socket.h>

#define SIZE_MAX_LEN 20
#define SLEEP_MS 25

static size_t key;

static size_t connections_len = 0;
static int *connections = NULL;

static void new_connection(const int new_fd)
{
    size_t incoming_key;
    char handshake_buff[sizeof(HANDSHAKE) - 1], key_buf[SIZE_MAX_LEN + 1];
    if
    (
        sizeof(handshake_buff) != read(new_fd, handshake_buff, sizeof(handshake_buff)) ||
        memcmp(handshake_buff, HANDSHAKE, sizeof(HANDSHAKE) - 1) ||
        (0 >= read(new_fd, key_buf, sizeof(key_buf))) ||
        (1 > sscanf(key_buf, "%zu", &incoming_key)) ||
        incoming_key != key
    ){
        fprintf(stderr, "Bad handshake on new connection.\n%.*s\n%s", (int) sizeof(handshake_buff), handshake_buff, key_buf);

        dprintf(new_fd, "Video-Sync-Fail");
        close(new_fd);
    }

    brealloc(connections, ++connections_len * sizeof(*connections));

    connections[connections_len - 1] = new_fd;

    fprintf(stderr, "Connection #%zu accepted.\n", connections_len);
    dprintf(new_fd, "Video-Sync-Accept");
}

static int read_current_connections()
{
    return 0;
}

int remote_control_host_loop(const size_t port)
{
    FILE *const rand_stream = fopen("/dev/random", "r");
    if (!rand_stream)
    {
        perror("Couldn't open random stream");

        return 1;
    }

    if (fread(&key, sizeof(size_t), 1, rand_stream) != 1)
    {
        perror("Couldn't read from random stream");

        return 1;
    }

    if (fclose(rand_stream))
    {
        perror("Couldn't close random stream");

        return 1;
    }

    const int listener = socket(AF_INET, SOCK_STREAM, 0);

    int listener_flags;
    if ((fcntl(listener, F_GETFL, &listener_flags) == -1) || (fcntl(listener, F_SETFL, listener_flags | O_NONBLOCK) == -1))
    {
        perror("Couldn't set non-blocking");

        return 1;
    }

    if (setsockopt(listener, 0, SO_REUSEADDR, &(int){ 1 }, sizeof(int)))
    {
        perror("Couldn't set socket to reusable");

        return 1;
    }

    struct sockaddr_in listener_sockaddr_in =
    {
        .sin_family = AF_INET,
        .sin_port = htons(port),
        .sin_addr = { INADDR_ANY }
    };

    if (bind(listener, (struct sockaddr *) &listener_sockaddr_in, sizeof(listener_sockaddr_in)))
    {
        perror("Couldn't bind listener");

        return 1;
    }

    if (listen(listener, 64))
    {
        perror("Couldn't listen");

        return 1;
    }

    fprintf(stderr, "Host key: %zu\n", key);

    while (1)
    {
        const int new_fd = accept(listener, NULL, 0);
        if (new_fd == -1)
        {
            if (errno != EAGAIN)
            {
                perror("Couldn't accept");

                return 1;
            }

            if (read_current_connections())
            {
                return 1;
            }

            usleep(1000 * SLEEP_MS);
        }
        else
        {
            new_connection(new_fd);
        }
    }

    return 0;
}
