#include <stdio.h>
#include <curl/curl.h>
#include <string.h>
#include <stdlib.h>

struct Buffer { // blueprint for a growable buffer: a pointer plus how much is used
  char *data; // pointer to the actual bytes on the heap
  size_t size; // how many bytes are currently stored
};

size_t callback(void *contents, size_t size, size_t nmemb, void *userp); // prototype, so main can reference callback before its full definition

size_t callback(void *contents, size_t size, size_t nmemb, void *userp) {
  struct Buffer *buf = (struct Buffer *)userp; // userp is untyped; cast it to a pointer to our Buffer struct
  size_t total_size = size * nmemb; // total bytes in this incoming chunk

  char *new_data = realloc(buf->data, buf->size + total_size + 1); // grow the buffer to fit old data + new chunk + 1 byte for '\0'
  if (new_data == NULL) { // check if realloc failed
    return 0; // returning 0 (not total_size) tells libcurl something went wrong, which aborts the transfer
  }
  buf->data = new_data; // only update buf->data once we know realloc succeeded

  memcpy(buf->data + buf->size, contents, total_size); // copy the new chunk in, starting right after the existing data
  buf->size += total_size; // update our tracked size to include this chunk
  buf->data[buf->size] = '\0'; // manually terminate the string, since memcpy never does this for us

  return total_size; // tell curl we successfully handled every byte it gave us
}

int main(void) {
  struct Buffer buf; // create the real instance that will hold our growing response
  buf.data = malloc(1); // start with a tiny 1-byte allocation so realloc has something valid to grow from
  buf.size = 0; // nothing stored yet

  curl_global_init(CURL_GLOBAL_DEFAULT); // one-time setup for the whole program
  CURL *handle = curl_easy_init(); // create a handle for this request

  curl_easy_setopt(handle, CURLOPT_USERAGENT, "learn-curl/1.0"); // identify ourselves to the server
  curl_easy_setopt(handle, CURLOPT_URL, "https://httpbin.org/get"); // set the target URL
  curl_easy_setopt(handle, CURLOPT_TIMEOUT, 10L); // give up after 10 seconds if nothing comes back

  curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, callback); // register our callback to receive response chunks
  curl_easy_setopt(handle, CURLOPT_WRITEDATA, &buf); // pass the address of our whole struct, so the callback can reach both data and size

  CURLcode res = curl_easy_perform(handle); // fire the request, capture the result code

  if (res != CURLE_OK) { // check whether the request itself failed
    fprintf(stderr, "Request failed: %s\n", curl_easy_strerror(res)); // print a readable reason to the error stream
    free(buf.data); // clean up whatever memory we'd allocated before bailing out
    curl_easy_cleanup(handle); // free the handle too
    curl_global_cleanup(); // and the global state
    return 1; // signal failure to whoever ran this program
  }

  printf("%s\n", buf.data); // print the fully assembled response

  free(buf.data); // release the heap memory now that we're done reading it
  curl_easy_cleanup(handle); // free the handle
  curl_global_cleanup(); // one-time teardown for the whole program

  return 0; // signal success
}