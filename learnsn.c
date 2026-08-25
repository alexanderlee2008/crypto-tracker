#include <stdio.h>

int main(void) {
    char message[50]; // empty 50-byte buffer, nothing in it yet

    int coin_count = 3;

    // snprintf takes the format string "Tracking %d coins", replaces %d with
    // coin_count's value (3), and writes the result "Tracking 3 coins" into message.
    // sizeof(message) = 50, so snprintf will never write more than 50 bytes into
    // message, no matter how long the formatted result would otherwise be —
    // if the result would be longer, it truncates safely instead of overflowing.
    snprintf(message, sizeof(message), "Tracking %d coins", coin_count);

    printf("%s\n", message); // just prints whatever ended up in message: "Tracking 3 coins"

    return 0;
}