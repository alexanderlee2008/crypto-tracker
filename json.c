#include <stdio.h>
#include <cjson/cJSON.h>
#include "json.h"

void print_coins(const char *json_string) {
    cJSON *root = cJSON_Parse(json_string); // use the parameter, not buf.data directly — json.c doesn't know about buf
    if (root == NULL) {
        fprintf(stderr, "Parse failed\n");
        return; // note: just "return;" not "return 1;" — this function returns void, not int
    }

    cJSON *coin = NULL;
    cJSON_ArrayForEach(coin, root) {
        const char *name = coin->string;
        cJSON *price = cJSON_GetObjectItem(coin, "usd");
        cJSON *change = cJSON_GetObjectItem(coin, "usd_24h_change");

        printf("%-10s: $%10.2f (%6.2f%%)\n", name, price->valuedouble, change->valuedouble);
    }

    cJSON_Delete(root);
}