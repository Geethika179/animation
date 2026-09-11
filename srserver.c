#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 6000
#define MAX_FRAMES 20

typedef struct
{
    int seq;
    char data[100];
} Frame;

int main()
{
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    Frame frame;
    int received[MAX_FRAMES] = {0};
    int choice, ack;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sockfd < 0)
    {
        printf("Socket creation failed!\n");
        return 0;
    }

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        printf("Bind failed!\n");
        close(sockfd);
        return 0;
    }

    printf("\n===== SELECTIVE REPEAT RECEIVER =====\n");

    while (1)
    {
        recvfrom(sockfd, &frame, sizeof(Frame), 0,
                 (struct sockaddr *)&client_addr, &addr_len);

        printf("\n---------------------------------\n");
        printf("Frame %d Received : %s\n", frame.seq, frame.data);

  
        if (received[frame.seq] == 1)
        {
            printf("Duplicate Frame %d\n", frame.seq);

            ack = frame.seq;

            sendto(sockfd, &ack, sizeof(ack), 0,
                   (struct sockaddr *)&client_addr, addr_len);

            printf("ACK %d Sent Again\n", ack);
            continue;
        }

        printf("1. Accept\n2. Drop\nEnter Choice : ");
        scanf("%d", &choice);

        if (choice == 2)
        {
            printf("Frame %d Dropped\n", frame.seq);
            printf("No ACK Sent\n");
            continue;
        }

        received[frame.seq] = 1;

        ack = frame.seq;

        sendto(sockfd, &ack, sizeof(ack), 0,
               (struct sockaddr *)&client_addr, addr_len);

        printf("Frame %d Accepted\n", frame.seq);
        printf("ACK %d Sent\n", ack);
    }

    close(sockfd);
    return 0;
}

