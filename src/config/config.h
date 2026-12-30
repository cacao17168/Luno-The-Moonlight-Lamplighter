#ifndef CONFIG_H_
#define CONFIG_H_

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct config_doc_s config_doc_t;
typedef struct config_node_s config_node_t;

config_doc_t *config_load_file(const char *filename);
void config_free(config_doc_t *doc);
config_node_t *config_get_root(config_doc_t *doc);
config_node_t *config_get_node(config_node_t *obj, const char *key);
const char *config_get_str(config_node_t *obj, const char *key, const char *def_val);
int64_t config_get_int(config_node_t *obj, const char *key, int64_t def_val);
double config_get_float(config_node_t *obj, const char *key, double def_val);
bool config_get_bool(config_node_t *obj, const char *key, bool def_val);
size_t config_array_size(config_node_t *arr);
config_node_t *config_array_get(config_node_t *arr, size_t idx);

#endif
