# 7a) Implementation of Go-Back-N Protocol - Sliding Window

## 🎯 Aim
To write and execute a program for the Go-Back-N protocol using the sliding window technique.

## 🛠️ Equipments Required
- Personal Computer
- C Compiler (`gcc` / Code::Blocks)

## 📋 Procedure
1. Open a new C file in Code::Blocks (or any C IDE) and type the program.
2. Save the file as [`go_back_n_sliding_window.c`](./go_back_n_sliding_window.c).
3. Compile and run the program.
4. Enter the number of frames and content for each frame.
5. Simulate packet loss by entering a frame number without ACK (or `0` when all frames are acknowledged) and verify the Go-Back-N sliding window retransmission.

## 💻 Program
> Source File: [`go_back_n_sliding_window.c`](./go_back_n_sliding_window.c)

```c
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
```

## 🖥️ Output
![Go-Back-N Sliding Window Output](./exp7a_output.png)

## ✅ Result
Thus, the Go-Back-N protocol using the sliding window technique was successfully implemented, compiled, and verified.
