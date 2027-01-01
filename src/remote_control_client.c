#define _REMOTE_CONTROL_INTERNAL
#include "remote_control.h"

#include "local_player_controls.h"

#include <stdio.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>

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

    int previous_status = local_player_controls_status();
    size_t previous_time = local_player_controls_time();

    while (1)
    {
        const int current_status = local_player_controls_status();
        const size_t current_time = local_player_controls_time();

        // Placeholder

        previous_status = current_status;
        previous_time = current_time;
    }
}
