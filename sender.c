#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define PORT 6000
#define SERVER_IP "127.0.0.1"
#define TOTAL_FRAMES 4

typedef struct {
    int seq_no;
    char data[1024];
} Frame;

int main() {
    int sock_fd;
    struct sockaddr_in server_addr;
    socklen_t addr_len = sizeof(server_addr);
    
    Frame send_frame;
    int ack_recv;
    int current_frame = 1;
    int seq_num = 0;

    sock_fd = socket(AF_INET, SOCK_DGRAM, 0);

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    // Set a 3-second receive timeout on the socket to simulate Stop-and-Wait timeout
    struct timeval tv;
    tv.tv_sec = 3;
    tv.tv_usec = 0;
    setsockopt(sock_fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    printf("=== Client (Sender) Initialized ===\n");

    while (current_frame <= TOTAL_FRAMES) {
        printf("\n[SENDER] Preparing Frame %d (Seq: %d)\n", current_frame, seq_num);
        printf("Enter text data to send: ");
        scanf("%s", send_frame.data);
        send_frame.seq_no = seq_num;

        int retransmit = 1;
        while (retransmit) {
            printf("[SENDER] Sending Frame %d...", current_frame);
            sendto(sock_fd, &send_frame, sizeof(send_frame), 0, (struct sockaddr *)&server_addr, addr_len);

            // Wait for ACK
            printf(" Waiting for ACK...\n");
            int bytes_received = recvfrom(sock_fd, &ack_recv, sizeof(ack_recv), 0, (struct sockaddr *)&server_addr, &addr_len);

            if (bytes_received < 0) {
                // Socket read timed out
                printf("[SENDER] Timeout! No ACK received. Retransmitting...\n");
            } else {
                if (ack_recv == seq_num) {
                    printf("[SENDER] Success: Received valid ACK %d\n", ack_recv);
                    seq_num = 1 - seq_num; // Alternate sequence number (0 -> 1 or 1 -> 0)
                    current_frame++;
                    retransmit = 0; // Break out to send next frame
                } else {
                    printf("[SENDER] Error: Received invalid/old ACK %d. Retransmitting...\n", ack_recv);
                }
            }
        }
    }

    printf("\nAll frames sent successfully!\n");
    close(sock_fd);
    return 0;
}
