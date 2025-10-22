#ifndef SD_UTILS_H
#define SD_UTILS_H

#include "kv.h"


/**
 * convert encoded characters in url to original characters
 */
static void url_decode(char *src)
{
    char *dst = src;
    while (*src) {
        if (*src == '+') {
            *dst++ = ' ';
            src++;
        } else if (*src == '%' && isxdigit((unsigned char)src[1])
                               && isxdigit((unsigned char)src[2])) {
            char hex[3] = { src[1], src[2], '\0' };
            *dst++ = (char)strtol(hex, NULL, 16);
            src += 3;
        } else {
            *dst++ = *src++;
        }
    }
    *dst = '\0';
}

static kv_t *parse_query(char *url) {
    DEBUG("parse query: %s", url);
    // Find the '?' that starts the query string
    char *q = strchr(url, '?');
    if (!q) return NULL;    // no query part
    *q++ = '\0';            // terminate base URL, q points to first param

    // Strip fragment identifier if present (#…)
    char *hash = strchr(q, '#');
    if (hash) *hash = '\0';

    kv_t *head = NULL;
    kv_t *tail = NULL;

    // Split on '&'
    char *pair, *saveptr;
    for (pair = strtok_r(q, "&", &saveptr);
         pair != NULL;
         pair = strtok_r(NULL, "&", &saveptr))
    {
        // Split on '='
        char *eq = strchr(pair, '=');
        if (eq) *eq = '\0';     // now pair = key, eq+1 = value
        else eq = "";           // key without value → empty string

        //Decode both sides
        url_decode(pair);
        url_decode(eq ? eq + 1 : "");

        // Allocate node
        kv_t *node = calloc(1, sizeof(kv_t));
        node->key   = pair;
        node->value = eq ? eq + 1 : "";

        // Append to list
        if (!head) head = tail = node;
        else { tail->next = node; tail = node; }
    }

    return head;
}



static size_t split_path(char *path, char ***outTokens)
{
    size_t count = 0;
    char **tokens = NULL;

    /* Skip a leading '/' – it produces an empty token we don't want */
    if (*path == '/') ++path;

    char *saveptr;
    for (char *tok = strtok_r(path, "/", &saveptr);
         tok != NULL;
         tok = strtok_r(NULL, "/", &saveptr))
    {
        tokens = realloc(tokens, (count + 1) * sizeof(char *));
        tokens[count++] = tok;
    }

    *outTokens = tokens;
    return count;
}



/* ------------------------------------------------------------------
   split_url
   Input : full request string (e.g. "/api/v1/users/42?sort=asc&page=2")
   Output: *path_out   – newly allocated string containing only the path
           *query_out  – newly allocated string containing the raw query
                         (NULL if no query part)
   Returns 0 on success, non‑zero on allocation failure.
   ------------------------------------------------------------------ */
static int split_url(const char *url, char **path_out, char **query_out)
{
    DEBUG("splitting URL: %s", url)
    const char *q = strchr(url, '?');               /* locate first '?' */
    size_t path_len = q ? (size_t)(q - url) : strlen(url);

    *path_out  = malloc(path_len + 1);
    if (!*path_out) return -1;
    memcpy(*path_out, url, path_len);
    (*path_out)[path_len] = '\0';

    if (q) {
        /* skip the '?' itself */
        *query_out = strdup(q + 1);
        if (!*query_out) { free(*path_out); return -1; }
    } else {
        *query_out = NULL;
    }
    return 0;
}

static int split_protocol(const char *url, char **out)
{
    // there is http:// and https://
    // we could say if 4th index is s then https?
    // or just find first instance of / and +1 to split, the see if contains s
    
    const char *q = strchr(url, '/'); // locate first '/'
    size_t path_len = q ? (size_t)(q - url) : safe_strlen(url);

    *out = malloc(path_len + 1);
    if (!*out) return -1;
    memcpy(*out, url, path_len);
    (*out)[path_len] = '\0';

}

static int split_host(const char *url, char **path_out, char **query_out)
{
    const char *q = strchr(url, '?');               /* locate first '?' */
    size_t path_len = q ? (size_t)(q - url) : strlen(url);

    *path_out  = malloc(path_len + 1);
    if (!*path_out) return -1;
    memcpy(*path_out, url, path_len);
    (*path_out)[path_len] = '\0';

    if (q) {
        /* skip the '?' itself */
        *query_out = strdup(q + 1);
        if (!*query_out) { free(*path_out); return -1; }
    } else {
        *query_out = NULL;
    }
    return 0;
}




#endif // UTILS_H
