#include <stdio.h>
#include <curl/curl.h>
#include <string.h>

size_t callback(void *contents, size_t size, size_t nmemb, void *userp); // prototype

int main(void) {
  
char response[4096] = {0}; // acts as storage to store the response; passed to curl via WRITEDATA

  curl_global_init(CURL_GLOBAL_DEFAULT); // one-time internal setup for the whole program, not tied to handle count
  CURL *handle = curl_easy_init(); // creates a handle (config object) for one request.

  curl_easy_setopt(handle, CURLOPT_USERAGENT, "learn-curl/1.0"); // nametag. Some severs reject or block request that don't id themselves. Its like getting you id checked before you go inside a club. Server is the bouncer.
  curl_easy_setopt(handle, CURLOPT_URL, "https://httpbin.org/get"); // sets one config value on the handle, no network activity. Like identifying the address handle is to request.
  curl_easy_setopt(handle, CURLOPT_TIMEOUT, 10L); // Like a time bomb. If the request takes longer than time allows, it with give up.

  curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, callback); // tells curl which function to call every time a chunk of response data arrives.
  curl_easy_setopt(handle, CURLOPT_WRITEDATA, response); // tells curl what pointer to hand that function each time (the buffer it should write into).

  CURLcode res = curl_easy_perform(handle); // actually sends the request and waits for the response; the only network-touching line. Send the request, and this time actually keep the result instead of throwing it away, so we can check if it worked.

  if(res != CURLE_OK) {
    fprintf(stderr, "Request failed: %s\n", curl_easy_strerror(res)); // curl_easy_strerror(res) — takes your CURLcode (a number/enum value) and converts it into an actual readable sentence describing what went wrong, e.g. "Couldn't resolve host name."
    // fprintf(stderr, ...) is like printf, but writes to the error stream instead of standard output, so errors stay separate from normal program output.
    return 1;
  }

  printf("%s\n", response);

  curl_easy_cleanup(handle); // frees the handle's memory.
  curl_global_cleanup(); // one-time teardown of libcurl's internal state, independent of how many handles were created

  return 0;
}

size_t callback(void *contents, size_t size, size_t nmemb, void *userp) {
  // contents = pointer to the new incoming chunk (the letter that just arrived)
  char *response = (char *)userp; // userp = pointer to main's buffer (the house). cast from void* to char* so we can use string functions on it
  size_t total_size = size * nmemb; // how many bytes are in this chunk
  strncat(response, (char *)contents, total_size); // append contents (new chunk) onto response (the accumulating buffer) — two different pointers, not the same thing
  return total_size; // tell curl "I handled all the bytes you gave me this time"
}

/*

So here's the actual danger: if the response ever grew large enough that appending total_size more bytes onto response would push past 4096 bytes total, strncat doesn't stop, refuse, or truncate safely — it keeps writing anyway, past the end of your buffer, into memory that doesn't belong to it. That's a buffer overflow — undefined behavior, can crash your program or silently corrupt other memory.

Option A — size generously and accept the cap. Bump the buffer to something like 16KB or 32KB, which comfortably covers even a large multi-coin JSON response, and just accept there's technically still a ceiling. Simple, good enough for a bounded set of known coins.

Option B — grow the buffer dynamically with realloc. Instead of a fixed-size array, you allocate memory that expands as more chunks arrive, so there's no hard ceiling at all. More correct, more complex — this is what production libcurl code usually does.

*/
