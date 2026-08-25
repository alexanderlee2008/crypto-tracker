#include <stdio.h>
#include <string.h> // needed for strncat and strlen

int main(int argc, char *argv[]) {
    char coin_list[256] = {0}; // empty buffer we'll build the comma-separated list into

    for (int i = 1; i < argc; i++) { // start at 1 to skip the program name, go until the last argument
        // append this coin name onto coin_list. The size limit recalculates remaining
        // space every time: total size (256) minus what's already used (strlen) minus 1
        // for the null terminator — so it never overflows even as the buffer fills up
        strncat(coin_list, argv[i], sizeof(coin_list) - strlen(coin_list) - 1);

        if (i < argc - 1) { // true unless we're on the very last coin (argv[argc-1])
            strncat(coin_list, ",", sizeof(coin_list) - strlen(coin_list) - 1); // add separator, same safe-size logic
        }
    }

    printf("%s\n", coin_list); // print the finished comma-separated string, e.g. "bitcoin,ethereum,solana"
    return 0;
}