#include <stdio.h>
#include <string.h>
#include <curl/curl.h>
#include <cjson/cJSON.h>
#include <stdlib.h>
#include "http.h" // pull in the declaration/struct so this file's definition matches it
#include "json.h"

int main(int argc, char *argv[]) {

  const char *coingecko_api_key = getenv("CoinGecko_API_Key");

  if (coingecko_api_key == NULL) {
    fprintf(stderr, "CoinGecko_API_Key is not set\n");
    return 1;
  }

  struct Buffer buf;
  buf.data = malloc(1);
  buf.size = 0;

  if(argc < 2) {
    fprintf(stderr, "Usage: %s bitcoin\n", argv[0]);
    return 1;
  }

  char coin_list[256] = {0};

  for(int i = 1; i < argc; i++) {
    strncat(coin_list, argv[i], sizeof(coin_list) - strlen(coin_list) - 1);

    if (i < argc - 1) { 
      strncat(coin_list, ",", sizeof(coin_list) - strlen(coin_list) - 1);
    }
  }

  char url[256];
  snprintf(url, sizeof(url), "https://api.coingecko.com/api/v3/simple/price?ids=%s&vs_currencies=usd&include_24hr_change=true", coin_list);

  CURLcode res = fetch_prices(url, coingecko_api_key, &buf);

  if(res != CURLE_OK) {
    fprintf(stderr, "Request failed: %s\n", curl_easy_strerror(res));
    return 1;
  }

  if (strcmp(buf.data, "{}") == 0) {
    fprintf(stderr, "No data found for '%s' — check the coin name\n", coin_list);
    return 1;
  }
  
  int count = print_coins(buf.data);

  if(count != argc - 1) {
    fprintf(stderr, "Some coins were not found — check the coin names\n");
  }

  free(buf.data);

  return 0;

}