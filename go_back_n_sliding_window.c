#include <stdio.h>

#define WINDOW_SIZE 4

int main(void) {
    int i, n, window_start = 1, ack;

    printf("SLIDING WINDOW PROTOCOL\n");
    printf("GO BACK N ARQ\n");
    printf("Enter the number of frames to send: ");
    fflush(stdout);
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of frames.\n");
        return 1;
    }

    char frame[n + 1][50];
    for (i = 1; i <= n; i++) {
        printf("Content for frame %d: ", i);
        fflush(stdout);
        scanf("%49s", frame[i]);
    }

    while (window_start <= n) {
        printf("\nSending frames:");
        for (i = window_start; i < window_start + WINDOW_SIZE && i <= n; i++) {
            printf(" Frame %d", i);
        }
        printf("\nEnter frame number with no ACK (or 0 for all ACK): ");
        fflush(stdout);
        if (scanf("%d", &ack) != 1) {
            break;
        }

        if (ack == 0) {
            printf("\nAll frames acknowledged. Moving window forward.\n");
            window_start += WINDOW_SIZE;
        } else if (ack >= window_start && ack < window_start + WINDOW_SIZE && ack <= n) {
            printf("\nNo Acknowledgement for frame %d.\n", ack);
            printf("Resending frames starting from frame %d:\n", ack);
            window_start = ack;
        } else {
            printf("\nInvalid frame number. Resending current window.\n");
        }
    }

    printf("\nAll frames sent successfully.\n");
    return 0;
}
