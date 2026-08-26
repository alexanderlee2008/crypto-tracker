#ifndef HTTP_H // include guard: prevents this file's contents from being pasted in twice if multiple files include it
#define HTTP_H
#include <curl/curl.h>

struct Buffer {
    char *data;
    size_t size;
};

size_t callback(void *contents, size_t size, size_t nmemb, void *userp); // just the declaration

CURLcode fetch_prices(const char *url, const char *api_key, struct Buffer *buf); // declaration for the whole request sequence

#endif