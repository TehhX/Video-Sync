#define _REMOTE_CONTROL_INTERNAL
#include "remote_control.h"

#include "local_player_controls.h"

#include <stdio.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>

static int send_state(const local_player_status_t local_player_status, const int connection_fd)
{
    if (sizeof(local_player_status) != write(connection_fd, &local_player_status, sizeof(local_player_status)))
    {
        fprintf(stderr, "Failed to send state.\n");

        return 1;
    }

    return 0;
}

int remote_control_client_loop(const char *const host_ipstr, const size_t host_port, const size_t host_key)
{
    const int host_socket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in host_sockaddr_in =
    {
        .sin_family = AF_INET,
        .sin_port = htons((uint16_t) host_port)
    };

    if (1 != inet_pton(AF_INET, host_ipstr, &host_sockaddr_in.sin_addr))
    {
        perror("Couldn't convert IP to binary");

        return 1;
    }

    if (connect(host_socket, (struct sockaddr *) &host_sockaddr_in, sizeof(host_sockaddr_in)))
    {
        perror("Couldn't connect to IP");

        return 1;
    }

    // TODO: Add version to initiating handshake
    dprintf(host_socket, HANDSHAKE_INITIATE "%zu", host_key);

    char answer_buf[sizeof(HANDSHAKE_ANSWER) - 1];
    if ((sizeof(answer_buf) != read(host_socket, answer_buf, sizeof(answer_buf))) || memcmp(answer_buf, HANDSHAKE_ANSWER, sizeof(answer_buf)))
    {
        fprintf(stderr, "Bad handshake answer, closing socket.\n");

        close(host_socket);

        return 1;
    }

    int host_socket_flags;
    if ((fcntl(host_socket, F_GETFL, &host_socket_flags) == -1) || (fcntl(host_socket, F_SETFL, host_socket_flags | O_NONBLOCK) == -1))
    {
        perror("Couldn't set socket to non-blocking");

        return 1;
    }

    local_player_status_t previous_status = local_player_controls_status();

    while (1)
    {
        const local_player_status_t current_status = local_player_controls_status();

        char incoming_buf[MESSAGE_SIZE];
        const ssize_t read_retval = read(host_socket, incoming_buf, sizeof(incoming_buf));
        if (read_retval == READ_EMPTY)
        {
            if (previous_status != current_status)
            {
                send_state(current_status, host_socket);
            }
        }
        else if (read_retval == READ_CLOSED)
        {
            fprintf(stderr, "Connection closed by host, exiting.\n");

            return 0;
        }
        else
        {
            local_player_time_t incoming_seconds;
            local_player_status_t incoming_status;

            memcpy(&incoming_seconds, incoming_buf, sizeof(local_player_time_t));
            memcpy(&incoming_status, incoming_buf + sizeof(local_player_time_t), sizeof(local_player_status_t));

            fprintf(stderr, "Received time " local_player_time_s " status %c.\n", incoming_seconds, incoming_status);

            if (local_player_controls_seek(incoming_seconds) || local_player_controls_set_status(incoming_status))
            {
                fprintf(stderr, "Failed to manipulate media, exiting.\n");
                close(host_socket);

                return 1;
            }
        }

        previous_status = current_status;

        usleep(1000 * SLEEP_MS);
    }
}
