#include <stdio.h>
#include <cjson/cJSON.h> 
// cJSON's header, gives access to cJSON_Parse, cJSON_GetObjectItem, etc.

int main(void) {
    const char *sample = "{\"bitcoin\":{\"usd\":78924,\"usd_24h_change\":1.75}}"; // hardcoded test JSON, no networking involved

    cJSON *root = cJSON_Parse(sample); // parse the string into a tree of cJSON objects, root points at the top level
    if (root == NULL) { // check whether parsing actually succeeded
        fprintf(stderr, "Parse failed\n"); // print error if the string wasn't valid JSON
        return 1;
    }

    cJSON *bitcoin = cJSON_GetObjectItem(root, "bitcoin"); // reach into root, grab the object stored under the key "bitcoin"
    cJSON *price = cJSON_GetObjectItem(bitcoin, "usd"); // reach into that bitcoin object, grab the value stored under "usd"
    cJSON *pricechange = cJSON_GetObjectItem(bitcoin, "usd_24h_change");
    
    printf("Bitcoin price: %f. Price change is %.2f.\n", price->valuedouble, pricechange->valuedouble); // price is a cJSON number node; valuedouble holds its actual numeric value

    cJSON_Delete(root); // free all memory cJSON allocated while parsing — cJSON manages its own heap allocations, must be cleaned up manually
    return 0;
}