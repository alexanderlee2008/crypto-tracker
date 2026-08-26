#include <stdio.h>
#include "mathstuff.h" // gives learnsplit.c the declaration of add, so it knows add exists and its signature

int main(void) {
    int result = add(3, 4);
    printf("%d\n", result);
    return 0;
}