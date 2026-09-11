#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define PORT 6000
#define TOTAL_FRAMES 5

typedef struct
{
    int seq;
    char data[100];
} Frame;

int main()
{
    int sock;
    struct sockaddr_in serv_addr;
    socklen_t addr_len = sizeof(serv_addr);

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0)
    {
        printf("\nSocket creation error\n");
        return -1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0)
    {
        printf("\nInvalid address / Address not supported\n");
        close(sock);
        return -1;
    }

    printf("Connected to Server (Receiver).\n\n");

    Frame frames[TOTAL_FRAMES];
    int acked[TOTAL_FRAMES] = {0};

    printf("--- Enter Data for Frames ---\n");

    for (int i = 0; i < TOTAL_FRAMES; i++)
    {
        frames[i].seq = i;

        printf("Enter data for Frame %d: ", i);
        scanf("%99s", frames[i].data);
    }

    printf("\n--- Starting Transmission ---\n\n");

    for (int i = 0; i < TOTAL_FRAMES; i++)
    {
        printf("[SENDER] Sending Frame %d with data: \"%s\"\n",
               frames[i].seq,
               frames[i].data);

        sendto(sock,
               &frames[i],
               sizeof(Frame),
               0,
               (struct sockaddr *)&serv_addr,
               addr_len);
    }

    printf("\n--- All Frames Sent ---\n");
    printf("Waiting for ACKs...\n\n");

    struct timeval tv;
    tv.tv_sec = 3;
    tv.tv_usec = 0;

    setsockopt(sock,
               SOL_SOCKET,
               SO_RCVTIMEO,
               &tv,
               sizeof(tv));

    int remaining = TOTAL_FRAMES;

    while (remaining > 0)
    {
        int ack;

        int n = recvfrom(sock,
                         &ack,
                         sizeof(ack),
                         0,
                         NULL,
                         NULL);

        if (n == sizeof(ack))
        {
            if (ack >= 0 &&
                ack < TOTAL_FRAMES &&
                !acked[ack])
            {
                acked[ack] = 1;
                remaining--;

                printf("ACK %d Received\n", ack);
            }
        }
        else
        {
            break;
        }
    }

    printf("\n--- ACK Checking Completed ---\n");

    int lost = 0;

    for (int i = 0; i < TOTAL_FRAMES; i++)
    {
        if (!acked[i])
        {
            lost++;
        }
    }

    if (lost > 0)
    {
        printf("\nLost Frames Detected:\n");

        for (int i = 0; i < TOTAL_FRAMES; i++)
        {
            if (!acked[i])
            {
                printf("Frame %d\n", i);
            }
        }

        printf("\n--- Retransmitting Lost Frames Only ---\n\n");

        for (int i = 0; i < TOTAL_FRAMES; i++)
        {
            if (!acked[i])
            {
                printf("[SENDER] Retransmitting Frame %d with data: \"%s\"\n",
                       frames[i].seq,
                       frames[i].data);

                sendto(sock,
                       &frames[i],
                       sizeof(Frame),
                       0,
                       (struct sockaddr *)&serv_addr,
                       addr_len);
            }
        }

        while (lost > 0)
        {
            int ack;

            int n = recvfrom(sock,
                             &ack,
                             sizeof(ack),
                             0,
                             NULL,
                             NULL);

            if (n == sizeof(ack))
            {
                if (ack >= 0 &&
                    ack < TOTAL_FRAMES &&
                    !acked[ack])
                {
                    acked[ack] = 1;
                    lost--;

                    printf("ACK %d Received\n", ack);
                }
            }
        }
    }

    printf("\n--- Simulation Completed Successfully ---\n");

    close(sock);

    return 0;
}