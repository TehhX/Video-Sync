#define _REMOTE_CONTROL_INTERNAL
#include "remote_control.h"

#include "common.h"
#include "local_player_controls.h"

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

static size_t key;

static size_t connections_len = 0;
static int *connections = NULL;

static void new_connection(const int new_fd)
{
    int new_fd_flags;
    if ((fcntl(new_fd, F_GETFL, &new_fd_flags) == -1) || (fcntl(new_fd, F_SETFL, new_fd_flags | O_NONBLOCK) == -1))
    {
        perror("Couldn't set new connection to non-blocking");

        return;
    }

    size_t incoming_key;
    char handshake_buff[sizeof(HANDSHAKE_INITIATE) - 1], key_buf[SIZE_MAX_LEN];
    if
    (
        sizeof(handshake_buff) != read(new_fd, handshake_buff, sizeof(HANDSHAKE_INITIATE) - 1) ||
        memcmp(handshake_buff, HANDSHAKE_INITIATE, sizeof(HANDSHAKE_INITIATE) - 1) ||
        (0 >= read(new_fd, key_buf, sizeof(key_buf))) ||
        (1 > sscanf(key_buf, "%zu", &incoming_key)) ||
        incoming_key != key
    ){
        fputs("Bad handshake on new connection.\n", stderr);

        dprintf(new_fd, "Video-Sync-Fail");
        close(new_fd);

        return;
    }

    brealloc(connections, ++connections_len * sizeof(*connections));
    connections[connections_len - 1] = new_fd;

    fprintf(stderr, "Connection #%zu accepted.\n", connections_len);
    dprintf(new_fd, HANDSHAKE_ANSWER);
}

static void send_to_all_connections(const local_player_time_t time, const local_player_status_t status, const int excepted)
{
    char outgoing_buf[MESSAGE_SIZE];
    memcpy(outgoing_buf, &time, sizeof(local_player_time_t));
    memcpy(outgoing_buf + sizeof(local_player_time_t), &status, sizeof(local_player_status_t));

    for (size_t i = 0; i < connections_len; ++i)
    {
        if (connections[i] == excepted)
        {
            continue;
        }

        if (sizeof(outgoing_buf) != write(connections[i], outgoing_buf, sizeof(outgoing_buf)))
        {
            perror("Error writing to connection");
        }
    }
}

// Returns 1 if closed and should be cleaned up
static int read_connection(const int connection_fd)
{
    local_player_status_t incoming_status;
    const ssize_t read_retval = read(connection_fd, &incoming_status, sizeof(incoming_status));

    if (read_retval == READ_EMPTY)
    {
        return 0;
    }
    else if (read_retval == READ_CLOSED)
    {
        return 1;
    }

    fprintf(stderr, "Received status %c.\n", incoming_status);

    if (local_player_controls_set_status(incoming_status) == 2)
    {
        fprintf(stderr, "Bad status %d received, closing connection.\n", incoming_status);

        close(connection_fd);

        return 1;
    }

    send_to_all_connections(local_player_controls_time(), incoming_status, connection_fd);

    return 0;
}

static int read_current_connections()
{
    for (size_t i = 0; i < connections_len; ++i)
    {
        if (read_connection(connections[i]))
        {
            memcpy(connections + i, connections + i + 1, sizeof(*connections) * (connections_len - i - 1));
            brealloc(connections, --connections_len * sizeof(*connections));

            --i;
        }
    }

    return 0;
}

int remote_control_host_loop(const size_t port)
{
    #ifdef VIDEO_SYNC_DEBUG
        key = SIZE_MAX;
    #else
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
    #endif

    const int listener = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0);

    if (setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &(int){ 1 }, sizeof(int)))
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

    local_player_status_t previous_status = local_player_controls_status();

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

            const local_player_status_t current_status = local_player_controls_status();
            if (current_status != previous_status)
            {
                fprintf(stderr, "Sending " local_player_time_s " %c\n", local_player_controls_time(), current_status);
                send_to_all_connections(local_player_controls_time(), current_status, 0);
            }

            previous_status = current_status;

            usleep(1000 * SLEEP_MS);
        }
        else
        {
            new_connection(new_fd);
        }
    }

    return 0;
}
