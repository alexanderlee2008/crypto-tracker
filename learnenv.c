#include <stdio.h>
#include <stdlib.h> // getenv lives here

int main(void) {
    const char *value = getenv("MY_TEST_VAR"); // look up an environment variable by name

    if (value == NULL) { // getenv returns NULL if the variable isn't set — same NULL-check pattern as malloc
        fprintf(stderr, "MY_TEST_VAR is not set\n");
        return 1;
    }

    printf("MY_TEST_VAR = %s\n", value); // if it exists, print its value
    return 0;
}