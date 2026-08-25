#include <stdio.h>
#include <string.h>
#include <curl/curl.h>
#include <cjson/cJSON.h>

size_t callback(void *contents, size_t size, size_t nmemb, void *userp);

size_t callback(void *contents, size_t size, size_t nmemb, void *userp) {
  char *response = (char *)userp;
  size_t total_size = size * nmemb;
  strncat(response, (char *)contents, total_size);
  return total_size;
}

int main(int argc, char *argv[]) {

char response[4096] = {0};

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


curl_global_init(CURL_GLOBAL_DEFAULT);
CURL *handle = curl_easy_init();

curl_easy_setopt(handle, CURLOPT_USERAGENT, "crypto-tracker");
curl_easy_setopt(handle, CURLOPT_URL, url);
curl_easy_setopt(handle, CURLOPT_TIMEOUT, 15L);

curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, callback);
curl_easy_setopt(handle, CURLOPT_WRITEDATA, response);


CURLcode res = curl_easy_perform(handle);

if(res != CURLE_OK) {
  fprintf(stderr, "Request failed: %s\n", curl_easy_strerror(res));
  return 1;
}

if (strcmp(response, "{}") == 0) {
  fprintf(stderr, "No data found for '%s' — check the coin name\n", coin_list);
  return 1;
}

cJSON *root = cJSON_Parse(response);
if (root == NULL) {
  fprintf(stderr, "Parse failed\n");
  return 1;
}

cJSON *coin = NULL;
    cJSON_ArrayForEach(coin, root) {
        const char *name = coin->string;
        cJSON *price = cJSON_GetObjectItem(coin, "usd");
        cJSON *change = cJSON_GetObjectItem(coin, "usd_24h_change");

        printf("%-10s: $%10.2f (%6.2f%%)\n", name, price->valuedouble, change->valuedouble);
    }

cJSON_Delete(root);



curl_easy_cleanup(handle);
curl_global_cleanup();

return 0;

}