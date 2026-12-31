#include "remote_control.h"
#include "local_player_controls.h"

#include <stdio.h>
#include <stdlib.h>

static void bad_arg(const char *const argument)
{
    fprintf(stderr, "Bad argument: \"%s\". Run without args for help.\n", argument);

    exit(1);
}

static void print_usage(const char *const invocation)
{
    fprintf
    (
        stderr
        ,
        "Usage: %s [Host: h | Client: c] [Client: IP] [Host: Port | Client: Port] [Client: Key]\n"
        "    Client Example: %s c 127.0.0.0 8080 12345678\n"
        "      Host Example: %s h 8080\n"
        ,
        invocation, invocation, invocation
    );
}

int main(const int argc, char *const *const argv)
{
    if (argc < 2)
    {
        print_usage(argv[0]);

        return 1;
    }

    if (local_player_controls_test())
    {
        fputs("playerctl not installed.\n", stderr);

        return 1;
    }

    if (argv[1][0] == 'h')
    {
        if (argc < 3)
        {
            print_usage(argv[0]);

            return 1;
        }

        size_t port;
        if (!sscanf(argv[2], "%zu", &port))
        {
            bad_arg(argv[2]);
        }

        return remote_control_host_loop(port);
    }
    else if (argv[1][0] == 'c')
    {
        if (argc < 5)
        {
            print_usage(argv[0]);

            return 1;
        }

        size_t port, key;
        if (!sscanf(argv[3], "%zu", &port))
        {
            bad_arg(argv[3]);
        }

        if (!sscanf(argv[4], "%zu", &key))
        {
            bad_arg(argv[4]);
        }

        return remote_control_client_loop(argv[2], port, key);
    }
    else
    {
        bad_arg(argv[1]);
    }
}
