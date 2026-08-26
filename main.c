#include <stdio.h>
#include <string.h>
#include <curl/curl.h>
#include <cjson/cJSON.h>
#include <stdlib.h>

struct Buffer {
    char *data; // pointer to the growing heap memory
    size_t size; // how many bytes are currently used
};

size_t callback(void *contents, size_t size, size_t nmemb, void *userp);

size_t callback(void *contents, size_t size, size_t nmemb, void *userp) {
    struct Buffer *buf = (struct Buffer *)userp; // cast to Buffer*, use -> since it's a pointer
    size_t total_size = size * nmemb;

    char *new_data = realloc(buf->data, buf->size + total_size + 1); // +1 for '\0'
    if (new_data == NULL) {
        return 0; // signals failure to libcurl
    }
    buf->data = new_data;

    memcpy(buf->data + buf->size, contents, total_size); // append after existing data
    buf->size += total_size;
    buf->data[buf->size] = '\0'; // memcpy doesn't null-terminate, you must

    return total_size;
}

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


  curl_global_init(CURL_GLOBAL_DEFAULT);
  CURL *handle = curl_easy_init();

  curl_easy_setopt(handle, CURLOPT_USERAGENT, "crypto-tracker");
  curl_easy_setopt(handle, CURLOPT_URL, url);
  curl_easy_setopt(handle, CURLOPT_TIMEOUT, 15L);

  struct curl_slist *headers = NULL;
  char header[128];
  snprintf(header, sizeof(header), "x-cg-demo-api-key: %s", coingecko_api_key);
  headers = curl_slist_append(headers, header);
  curl_easy_setopt(handle, CURLOPT_HTTPHEADER, headers);

  curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, callback);
  curl_easy_setopt(handle, CURLOPT_WRITEDATA, &buf);


  CURLcode res = curl_easy_perform(handle);

  if(res != CURLE_OK) {
    fprintf(stderr, "Request failed: %s\n", curl_easy_strerror(res));
    return 1;
  }

  if (strcmp(buf.data, "{}") == 0) {
    fprintf(stderr, "No data found for '%s' — check the coin name\n", coin_list);
    return 1;
  }

  cJSON *root = cJSON_Parse(buf.data);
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

  free(buf.data);
  curl_slist_free_all(headers);
  curl_easy_cleanup(handle);
  curl_global_cleanup();

  return 0;

}