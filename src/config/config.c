#include "config.h"

#define YYJSON_DISABLE_WRITER            1
#define YYJSON_DISABLE_MUTABLE           1
#define YYJSON_DISABLE_UTILS             1
#define YYJSON_DISABLE_UTF8_VALIDATION   1

#include "../../third_party/yyjson/yyjson.h"

config_doc_t *config_load_file(const char *filename) {
    yyjson_read_flag flg = YYJSON_READ_ALLOW_COMMENTS | YYJSON_READ_ALLOW_TRAILING_COMMAS;
    yyjson_doc *doc = yyjson_read_file(filename, flg, NULL, NULL);
    return (config_doc_t *)doc;
}

void config_free(config_doc_t *doc) {
    if(doc) {
        yyjson_doc_free((yyjson_doc *)doc);
    }
}

config_node_t *config_get_root(config_doc_t *doc) {
    if(!doc) return NULL;
    return (config_node_t *)yyjson_doc_get_root((yyjson_doc *)doc);
}

config_node_t *config_get_node(config_node_t *obj, const char *key) {
    if(!obj || !key) return NULL;
    return (config_node_t *)yyjson_obj_get((yyjson_val *)obj, key);
}

const char *config_get_str(config_node_t *obj, const char *key, const char *def_val) {
    if(!obj || !key || !def_val) return NULL;
    yyjson_val *val = yyjson_obj_get((yyjson_val *)obj, key);
    return yyjson_is_str(val) ? yyjson_get_str(val) : def_val;
}

int64_t config_get_int(config_node_t *obj, const char *key, int64_t def_val) {
    if(!obj || !key) return def_val;
    yyjson_val *val = yyjson_obj_get((yyjson_val *)obj, key);
    return yyjson_is_int(val) ? yyjson_get_int(val) : def_val;
}

double config_get_float(config_node_t *obj, const char *key, double def_val) {
    if(!obj || !key) return def_val;
    yyjson_val *val = yyjson_obj_get((yyjson_val *)obj, key);
    return yyjson_is_num(val) ? yyjson_get_num(val) : def_val;
}

bool config_get_bool(config_node_t *obj, const char *key, bool def_val) {
    if(!obj || !key) return def_val;
    yyjson_val *val = yyjson_obj_get((yyjson_val *)obj, key);
    return yyjson_is_bool(val) ? yyjson_get_bool(val) : def_val;
}

size_t config_array_size(config_node_t *arr) {
    if(!arr) return 0;
    return yyjson_is_arr((yyjson_val *)arr) ? yyjson_arr_size((yyjson_val *)arr) : 0;
}

config_node_t *config_array_get(config_node_t *arr, size_t idx) {
    if(!yyjson_is_arr((yyjson_val *)arr)) return NULL;
    return (config_node_t *)yyjson_arr_get((yyjson_val *)arr, idx);
}
