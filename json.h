#include <cjson/cJSON.h>
// found that ./ bitcoin {wrong coin name} returns {} — so we can check for that and print a helpful message
int print_coins(const char *json_string); // now returns how many coins it found