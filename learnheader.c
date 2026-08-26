#include <stdio.h>
#include <curl/curl.h>

int main(void) {
    struct curl_slist *headers = NULL; // start with an empty list — NULL means "no list yet"

    headers = curl_slist_append(headers, "X-Test: hello"); // add a custom header
    // curl_slist_append adds one header line to the list, returns the (possibly new) head of the list —
    // same reassignment pattern as realloc: always capture the return value back into your variable

    CURL *handle = curl_easy_init();
    curl_easy_setopt(handle, CURLOPT_URL, "https://httpbin.org/get");
    curl_easy_setopt(handle, CURLOPT_HTTPHEADER, headers); // hand the whole list to curl

    curl_easy_perform(handle);

    curl_easy_cleanup(handle);
    curl_slist_free_all(headers); // headers need their own cleanup, separate from the handle

    return 0;
}