#include <stdio.h>
#include <curl/curl.h>
// tool/library for transferring data with URLs
// libcurl is the client-side URL transfer library, supporting a range of protocols including HTTP, HTTPS, FTP, and more. It is widely used for making network requests in C/C++ applications.
// libcurl doesn't translate anything — it's the messenger that gives C, which has no built-in networking, the ability to fetch data from a URL as a plain string; parsing that string's structure (JSON) is a separate job for cJSON later.

int main() {
  curl_global_init(CURL_GLOBAL_DEFAULT); // Initialize libcurl globally
  CURL *handle = curl_easy_init(); // Create a CURL handle for making requests
  // curl_easy_setopt is a function that sets options for the CURL handle. It allows you to configure various aspects of the request, such as the URL, headers, and other parameters.
  curl_easy_setopt(handle, CURLOPT_URL, "https://api.coingecko.com/api/v3/simple/price?ids=bitcoin&vs_currencies=usd"); //CURLOPT_URL is an example of that --> means "Here's the URL to requenst"

  
}