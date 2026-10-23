#include "main.hpp"
#include "utils.hpp"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

struct server_config
{
    char camera_path[CAMERA_PATH_MAX_LENGTH];
    char socket_path[SOCKET_PATH_MAX_LENGTH];
};

static void print_help()
{
    (void)printf("Accepted flags:\n"
                 "    --help (prints this message)\n"
                 "    --camera [camera device, default: /dev/video0]\n"
                 "    --socket [socket path, default: /tmp/derco-server.sock]\n");
}

static void report_unprocessed(int argc, const char *const argv[], const bool processed[])
{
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

void *print_message_function(void *ptr);

int main(int argc, char *argv[])
{
    pthread_t Thread1, Thread2;

    char *message1 = "hello";
    char *message2 = "world";

    int thread1, thread2;

    thread1 = pthread_create(&Thread1, NULL, print_message_function,
                             (void *)message1);
    thread2 = pthread_create(&Thread2, NULL, print_message_function,
                             (void *)message2);

    pthread_join(Thread1, NULL);
    pthread_join(Thread2, NULL);

    printf("Thread 1 returns: %d\n", thread1);
    printf("Thread 2 returns: %d\n", thread2);

    return 0;
}

void *print_message_function(void *ptr)
{
    char *message = (char *)ptr;
    printf("%s\n", message);
    return NULL;
};
