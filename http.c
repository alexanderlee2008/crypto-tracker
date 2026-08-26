#include <string.h>
#include "http.h" // pull in the declaration/struct so this file's definition matches it
#include <stdlib.h>

size_t callback(void *contents, size_t size, size_t nmemb, void *userp) {
    struct Buffer *buf = (struct Buffer *)userp;
    size_t total_size = size * nmemb;

    char *new_data = realloc(buf->data, buf->size + total_size + 1);
    if (new_data == NULL) {
        return 0;
    }
    buf->data = new_data;

    memcpy(buf->data + buf->size, contents, total_size);
    buf->size += total_size;
    buf->data[buf->size] = '\0';

    return total_size;
}

CURLcode fetch_prices(const char *url, const char *api_key, struct Buffer *buf) {
    curl_global_init(CURL_GLOBAL_DEFAULT);
    CURL *handle = curl_easy_init();

    curl_easy_setopt(handle, CURLOPT_USERAGENT, "crypto-tracker");
    curl_easy_setopt(handle, CURLOPT_URL, url);
    curl_easy_setopt(handle, CURLOPT_TIMEOUT, 15L);

    struct curl_slist *headers = NULL;
    char header[128];
    snprintf(header, sizeof(header), "x-cg-demo-api-key: %s", api_key);
    headers = curl_slist_append(headers, header);
    curl_easy_setopt(handle, CURLOPT_HTTPHEADER, headers);

    curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, callback);
    curl_easy_setopt(handle, CURLOPT_WRITEDATA, buf);

    CURLcode res = curl_easy_perform(handle);

    curl_slist_free_all(headers);
    curl_easy_cleanup(handle);
    curl_global_cleanup();

    return res;
}