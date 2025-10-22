#ifndef SD_KV_H
#define SD_KV_H

#include "main.h"

typedef struct kv {
    char *key;       // NULL‑terminated, points inside the buffer
    char *value;     // NULL‑terminated, points inside the buffer
    struct kv *next;
} kv_t;

static size_t safe_strlen(const char *s) {
    return s ? strlen(s) : 0;
}


static kv_t *kv_new(const char *k, const char *v)
{
    kv_t *n = calloc(1, sizeof(kv_t));
    n->key   = strdup(k);
    n->value = strdup(v);
    return n;
}

static void kv_free(kv_t *head)
{
    while (head) {
        kv_t *tmp = head;
        head = head->next;
        free(tmp->key);
        free(tmp->value);
        free(tmp);
    }
}

#endif // SD_KV_H
