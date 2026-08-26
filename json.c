#include <stdio.h>
#include <cjson/cJSON.h>
#include "json.h"

int print_coins(const char *json_string) {
    cJSON *root = cJSON_Parse(json_string);
    if (root == NULL) {
        fprintf(stderr, "Parse failed\n");
        return -1; // signal failure distinctly from a real count (which is always >= 0)
    }

    cJSON *coin = NULL;
    cJSON_ArrayForEach(coin, root) {
        const char *name = coin->string;
        cJSON *price = cJSON_GetObjectItem(coin, "usd");
        cJSON *change = cJSON_GetObjectItem(coin, "usd_24h_change");

        printf("%-10s: $%10.2f (%6.2f%%)\n", name, price->valuedouble, change->valuedouble);
    }

    int count = cJSON_GetArraySize(root); // count before deleting, since root won't exist after
    cJSON_Delete(root);
    return count;
}