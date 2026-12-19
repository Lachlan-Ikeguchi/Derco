// PROJECT HEADERS

#include "main.hpp"
#include "utils.hpp"

// LIBRARY HEADERS

#include <bits/pthreadtypes.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// DATA STRUCTURES

struct server_config
{
    char camera_path[CAMERA_PATH_MAX_LENGTH];
    char socket_path[SOCKET_PATH_MAX_LENGTH];
};

// FUNCTION PROTOTYPES

static void  print_help();
static void  report_unprocessed(int argc, const char *const argv[], const bool processed[]);
static void  set_path(char *destination, size_t max_length, const char *source);
static void  process_argument(int argc, char *argv[], uint8_t index, bool processed[], struct server_config *config);
static void *print_number_function(void *ptr);

// ROUTINES

int main(int argc, char *argv[])
{
    ASSERT(argc < MAX_ARGUMENTS);

    bool argument_processed_flag[MAX_ARGUMENTS] = {false}; // true if processed
    argument_processed_flag[0]                  = true;    // First argument is always the binary location

    struct server_config config = {CAMERA_DEFAULT, SOCKET_DEFAULT};

    for (uint8_t i = 0; i < argc; i++)
    {
        if (argument_processed_flag[i])
        {
            continue;
        }

        process_argument(argc, argv, i, argument_processed_flag, &config);
    }

    report_unprocessed(argc, argv, argument_processed_flag);

    pthread_t threads[NUMBER_OF_THREADS];

    int integers[NUMBER_OF_THREADS];

    for (int i = 0; i < NUMBER_OF_THREADS; i++)
    {
        integers[i] = i * 2;
    }

    for (int i = 0; i < NUMBER_OF_THREADS; i++)
    {
        pthread_create(&threads[i], nullptr, print_number_function, (&integers[i]));
    }

    return 0;
}

// INTERNALS

static void print_help()
{
    (void)printf("Accepted flags:\n"
                 "    --help (prints this message)\n"
                 "    --camera [camera device, default: /dev/video0]\n"
                 "    --socket [socket path, default: /tmp/derco-server.sock]\n");
}

static void report_unprocessed(int argc, const char *const argv[], const bool processed[])
{
    ASSERT(argc < MAX_ARGUMENTS);

    bool unprocessed_exists = false;

    for (uint8_t i = 0; i < argc; i++)
    {
        if (!processed[i])
        {
            (void)fprintf(stderr, "unrecognised argument: %s\n", argv[i]);
            unprocessed_exists = true;
        }
    }

    if (unprocessed_exists)
    {
        print_help();
    }
}

static void set_path(char *destination, size_t max_length, const char *source)
{
    ASSERT(strlen(source) < max_length);
    (void)snprintf(destination, max_length, "%s", source);
}

static void process_argument(int argc, char *argv[], uint8_t index, bool processed[], struct server_config *config)
{
    ASSERT(argc < MAX_ARGUMENTS);

    if (strcmp(argv[index], "--help") == 0)
    {
        print_help();
        processed[index] = true;
    }
    else if (strcmp(argv[index], "--camera") == 0)
    {
        ASSERT(index + 1 < argc);
        set_path(config->camera_path, CAMERA_PATH_MAX_LENGTH, argv[index + 1]);
        processed[index]     = true;
        processed[index + 1] = true;
    }
    else if (strcmp(argv[index], "--socket") == 0)
    {
        ASSERT(index + 1 < argc);
        set_path(config->socket_path, SOCKET_PATH_MAX_LENGTH, argv[index + 1]);
        processed[index]     = true;
        processed[index + 1] = true;
    }
}

static void *print_number_function(void *ptr)
{
    const int *number = static_cast<int *>(ptr);
    printf("%i\n", *number);
    return nullptr;
};
