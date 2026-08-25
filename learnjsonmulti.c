#include <stdio.h>
#include <cjson/cJSON.h> // gives access to cJSON_Parse, cJSON_ArrayForEach, etc.

int main(void) {
    // real shape of your actual API response — three coins this time
    const char *sample = "{\"bitcoin\":{\"usd\":78924,\"usd_24h_change\":1.75},"
                          "\"ethereum\":{\"usd\":2482.34,\"usd_24h_change\":1.18},"
                          "\"solana\":{\"usd\":98.31,\"usd_24h_change\":3.13}}";

    cJSON *root = cJSON_Parse(sample); // parse the whole response into a tree
    if (root == NULL) {
        fprintf(stderr, "Parse failed\n");
        return 1;
    }

    cJSON *coin = NULL; // will hold each coin object in turn as we loop
    cJSON_ArrayForEach(coin, root) { // loops once per key in root — coin becomes bitcoin, then ethereum, then solana
        const char *name = coin->string; // coin->string holds this item's key name, e.g. "bitcoin"
        cJSON *price = cJSON_GetObjectItem(coin, "usd"); // same as before, just now inside the loop
        cJSON *change = cJSON_GetObjectItem(coin, "usd_24h_change");

        printf("%s: $%.2f (%.2f%%)\n", name, price->valuedouble, change->valuedouble); // %.2f = 2 decimal places
    }

    cJSON_Delete(root); // free everything cJSON allocated
    return 0;
}