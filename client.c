
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 6000
#define WINDOW_SIZE 4
#define MAX_FRAMES 20

typedef struct
{
    int seq_no;
    char data[100];
} Frame;

int main()
{
    int sockfd;
    struct sockaddr_in server_addr;
    socklen_t addr_len = sizeof(server_addr);

    Frame frame[MAX_FRAMES];

    int totalFrames;
    int base = 0;
    int next = 0;
    int ack;

    char ip[20];

    // Create UDP Socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sockfd < 0)
    {
        printf("Socket Creation Failed\n");
        return 0;
    }

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    printf("Enter Server IP: ");
    scanf("%s", ip);

    inet_pton(AF_INET, ip, &server_addr.sin_addr);

    printf("Enter Total Frames: ");
    scanf("%d", &totalFrames);

    // Create Frames
    for (int i = 0; i < totalFrames; i++)
    {
        frame[i].seq_no = i;
        sprintf(frame[i].data, "Frame-%d", i);
    }

    // Timeout = 5 seconds
    struct timeval tv;
    tv.tv_sec = 5;
    tv.tv_usec = 0;

    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO,
               &tv, sizeof(tv));

    while (base < totalFrames)
    {
        // Send Frames in Current Window
        while (next < base + WINDOW_SIZE &&
               next < totalFrames)
        {
            printf("Sending Frame %d\n",
                   frame[next].seq_no);

            sendto(sockfd,
                   &frame[next],
                   sizeof(Frame),
                   0,
                   (struct sockaddr *)&server_addr,
                   addr_len);

            next++;
        }

        // Receive ACK
        if (recvfrom(sockfd,
                     &ack,
                     sizeof(ack),
                     0,
                     NULL,
                     NULL) < 0)
        {
            printf("\nTimeout Occurred\n");
            printf("Go Back To Frame %d\n\n",
                   base);

            // Retransmit from first unacknowledged frame
            next = base;
        }
        else
        {
            printf("ACK %d Received\n", ack);

            // Slide Window
            if (ack >= base)
            {
                base = ack + 1;
            }
        }
    }

    printf("\nAll Frames Sent Successfully.\n");

    close(sockfd);

    return 0;
}