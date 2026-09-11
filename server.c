#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 6000

typedef struct
{
    int seq_no;
    char data[100];
} Frame;

int main()
{
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    Frame frame;
    int expected = 0;
    int ack;
    int choice;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sockfd < 0)
    {
        perror("Socket Creation Failed");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0)
    {
        perror("Bind Failed");
        close(sockfd);
        exit(1);
    }

    printf("=====================================\n");
    printf("      Go-Back-N Receiver Started\n");
    printf("=====================================\n");

    while (1)
    {
        recvfrom(sockfd, &frame, sizeof(Frame), 0,
                 (struct sockaddr *)&client_addr, &addr_len);

        printf("\n---------------------------------\n");
        printf("Frame %d Received\n", frame.seq_no);
        printf("Data : %s\n", frame.data);

        if (frame.seq_no == expected)
        {
            printf("\n1. Accept Frame\n");
            printf("2. Drop Frame (Simulate Loss)\n");
            printf("Enter Choice : ");
            scanf("%d", &choice);

            if (choice == 2)
            {
                printf("\nFrame %d Dropped.\n", frame.seq_no);
                printf("ACK Not Sent.\n");
                printf("Sender Will Timeout...\n");

                continue;
            }

            printf("Frame %d Accepted.\n", frame.seq_no);

            ack = frame.seq_no;

            sendto(sockfd, &ack, sizeof(ack), 0,
                   (struct sockaddr *)&client_addr, addr_len);

            printf("ACK %d Sent\n", ack);

            expected++;
        }
        else
        {
            printf("\nOut-of-Order Frame %d Discarded.\n",
                   frame.seq_no);

            ack = expected - 1;

            sendto(sockfd, &ack, sizeof(ack), 0,
                   (struct sockaddr *)&client_addr, addr_len);

            printf("Duplicate ACK %d Sent\n", ack);
        }
    }

    close(sockfd);

    return 0;
}