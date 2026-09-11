#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 6000

typedef struct {
    int seq_no;
    char data[1024];
} Frame;

int main() {
    int sock_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    
    Frame recv_frame;
    int ack_send;
    int expected_seq = 0;
    int simulated_choice;

    sock_fd = socket(AF_INET, SOCK_DGRAM, 0);

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    printf("=== Server (Receiver) Waiting for Frames ===\n");

    while (1) {
        // Clear buffer and wait for client frame
        recvfrom(sock_fd, &recv_frame, sizeof(recv_frame), 0, (struct sockaddr *)&client_addr, &addr_len);
        
        printf("\n---------------------------------------------\n");
        printf("[RECEIVER] Arrived -> Frame Seq: %d, Data: %s\n", recv_frame.seq_no, recv_frame.data);

        // Manually simulate network behavior
        printf("Simulate Network Condition:\n1. Accept Frame and Send ACK\n2. Drop Frame / Lose ACK (Simulate Timeout)\nEnter Choice: ");
        scanf("%d", &simulated_choice);

        if (simulated_choice == 2) {
            printf("[RECEIVER] Frame dropped / ACK lost simulated. Doing nothing.\n");
            continue; // Skip sending ACK to trigger sender timeout
        }

        if (recv_frame.seq_no == expected_seq) {
            printf("[RECEIVER] Correct frame sequence. Data accepted.\n");
            ack_send = expected_seq;
            expected_seq = 1 - expected_seq; // Update next expected sequence number
        } else {
            printf("[RECEIVER] Warning: Duplicate frame detected! Discarding data, resending last ACK.\n");
            ack_send = recv_frame.seq_no; // ACK the duplicate frame sequence number so client advances
        }

        // Send confirmation ACK back to client
        printf("[RECEIVER] Sending ACK %d back to client.\n", ack_send);
        sendto(sock_fd, &ack_send, sizeof(ack_send), 0, (struct sockaddr *)&client_addr, addr_len);
    }

    close(sock_fd);
    return 0;
}
