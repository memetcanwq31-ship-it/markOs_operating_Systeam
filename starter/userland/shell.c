#include <stdio.h>
#include <string.h>

int main(void) {
    char buffer[128];
    printf("MarkOS shell ready. Type 'help'\n");

    while (1) {
        printf("markos> ");
        if (!fgets(buffer, sizeof(buffer), stdin)) {
            break;
        }
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if (strcmp(buffer, "help") == 0) {
            printf("help info clear ls pkg\n");
        } else if (strcmp(buffer, "info") == 0) {
            printf("MarkOS 2026.0.1 userland\n");
        } else if (strcmp(buffer, "clear") == 0) {
            printf("\033[2J\033[H");
        } else if (strcmp(buffer, "exit") == 0) {
            break;
        } else {
            printf("Unknown command: %s\n", buffer);
        }
    }

    return 0;
}
