#include "remote_control.h"

#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int remote_control_host_loop(const size_t port)
{
    FILE *const rand_stream = fopen("/dev/random", "r");
    if (!rand_stream)
    {
        perror("Couldn't open random stream");

        return 1;
    }

    size_t key;
    if (fread(&key, sizeof(size_t), 1, rand_stream) != 1)
    {
        perror("Couldn't read from random stream");

        return 1;
    }

    const int listener = socket(AF_INET, SOCK_STREAM, 0);

    setsockopt(listener, 0, SO_REUSEADDR, &(int){ 1 }, sizeof(int));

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

    dprintf(host_socket, "Video-Sync-Client %zu\n", host_key);

    close(host_socket);

    return 0;
}
