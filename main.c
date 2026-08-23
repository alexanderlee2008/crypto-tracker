#include <stdio.h>
#include <string.h>
#include <curl/curl.h>
#include <curl/easy.h>
// tool/library for transferring data with URLs
// libcurl is the client-side URL transfer library, supporting a range of protocols including HTTP, HTTPS, FTP, and more. It is widely used for making network requests in C/C++ applications.
// libcurl doesn't translate anything — it's the messenger that gives C, which has no built-in networking, the ability to fetch data from a URL as a plain string; parsing that string's structure (JSON) is a separate job for cJSON later.

static size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
  char *response = (char *)userp;
  size_t total_size = size * nmemb;
  strncat(response, (char *)contents, total_size);
  return total_size;
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s bitcoin\n", argv[0]);
    return 1;
  }

  char url[256];
  snprintf(url, sizeof(url), "https://api.coingecko.com/api/v3/simple/price?ids=%s&vs_currencies=usd", argv[1]);
printf("\n");


char response[4096] = {0};


  curl_global_init(CURL_GLOBAL_DEFAULT); // Initialize libcurl globally
  CURL *handle = curl_easy_init(); // Create a CURL handle for making requests
  // curl_easy_setopt is a function that sets options for the CURL handle. It allows you to configure various aspects of the request, such as the URL, headers, and other parameters.
  

  if (handle == NULL) {
    fprintf(stderr, "Failed to initialize CURL handle\n");
    return 1;
  }

  curl_easy_setopt(handle, CURLOPT_USERAGENT, "crypto-tracker/1.0");

  curl_easy_setopt(handle, CURLOPT_URL, url); //CURLOPT_URL is an example of that --> means "Here's the URL to requenst"

  curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, write_callback); // Set the callback function to handle the response data

  curl_easy_setopt(handle, CURLOPT_WRITEDATA, &response); // Set the user data for the callback function


  CURLcode res = curl_easy_perform(handle); // Perform the request and get the response
  
  curl_easy_cleanup(handle); // Clean up the CURL handle
  curl_global_cleanup(); // Clean up libcurl globally

  if (res != CURLE_OK) {
    fprintf(stderr, "Request failed: %s\n", curl_easy_strerror(res));
    return 1;
  }

  if (strcmp(response, "{}") == 0) {
  fprintf(stderr, "No data found for '%s' — check the coin name\n", argv[1]);
  return 1;
}

printf("%s\n", response);

return res == CURLE_OK ? 0 : 1; // Return 0 if the request was successful, otherwise return 1

}