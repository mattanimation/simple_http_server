#ifndef SH_HANDLERS_H
#define SH_HANDLERS_H

#include "main.h"
#include "http.h"
#include "utils.h"

void home_get_handler(http_request_t *req, http_response_t *res) {
    DEBUG("HOME %s HANDLER", req->method);
    
    // setup all the response stuff
    res->status_code = HTTP_RESPONSE_STATUS_OK;
    const char *body = "<html><body><h1>WORD</h1></body></html>";
    set_http_body(&res, body);
    DEBUG("res body: %s", res->body);

    char content_len[HTTP_MAX_CONTENT_LENGTH]; // TODO replace with constant
    snprintf(content_len, sizeof(content_len), "%zu", 38);

    add_http_header(res, HeaderNames[HTTP_HEADER_CONTENT_LENGTH], content_len);
    add_http_header(res, HeaderNames[HTTP_HEADER_CONTENT_TYPE], ContentTypes[HTTP_CONTENT_TYPE_JSON]);
    add_http_header(&res, HeaderNames[HTTP_HEADER_CONNECTION], "close");
    
    INFO("Response Headers: ");
    print_headers(res->headers, res->header_count);
    
}

void hello_get_handler(http_request_t *req, http_response_t *res) {
    DEBUG("HELLO %s HANDLER", req->method);

    INFO("request params:")
    int id = -1;
    if(req->path_params != NULL){
        for (kv_t *p = req->path_params; p; p = p->next){
            INFO("path params:  %s = %s\n", p->key, p->value);
            if(strcmp(p->key, "id") == 0){
                id = atoi(p->value);
            }
        }
    }
    INFO("request query: ")
    if(req->query_params != NULL){
        for (kv_t *p = req->query_params; p; p = p->next)
            INFO("query params: key='%s'  value='%s'\n", p->key, p->value);
    }

    // read int all the request stuff
    // kv_t *params = get_query_params(req);
    // for (kv_t *p = params; p; p = p->next)
    //     printf("key='%s'  value='%s'\n", p->key, p->value);

    // don't forget to free when done
    // free_kv_list(params);

    // setup all the response stuff

    res->status_code = HTTP_RESPONSE_STATUS_OK;
    
    const char body[HTTP_BODY_MAX_LEN];
    snprintf(body, sizeof(body), "{\"hello_from\": \"get\", \"id\":\"%d\"}", id);
    int body_len = safe_strlen(body);
    set_http_body(res, body);
    DEBUG("res body: %s", res->body);

    char content_len[HTTP_MAX_CONTENT_LENGTH]; // TODO replace with constant
    snprintf(content_len, sizeof(content_len), "%zu", body_len);

    add_http_header(res, HeaderNames[HTTP_HEADER_CONTENT_LENGTH], content_len);
    add_http_header(res, HeaderNames[HTTP_HEADER_CONTENT_TYPE], ContentTypes[HTTP_CONTENT_TYPE_JSON]);
    print_headers(res->headers, res->header_count);
}

void hello_post_handler(http_request_t *req, http_response_t *res) {
    DEBUG("HELLO %s HANDLER", req->method);
    res->status_code = HTTP_RESPONSE_STATUS_OK;

    const char *body = "{\"hello_from\": \"post\"}";
    int body_len = safe_strlen(body);
    set_http_body(res, body);
    DEBUG("res body: %s", res->body);

    char content_len[HTTP_MAX_CONTENT_LENGTH]; // TODO replace with constant
    snprintf(content_len, sizeof(content_len), "%zu", body_len);

    add_http_header(res, HeaderNames[HTTP_HEADER_CONTENT_LENGTH], content_len);
    add_http_header(res, HeaderNames[HTTP_HEADER_CONTENT_TYPE], ContentTypes[HTTP_CONTENT_TYPE_JSON]);
}

void hello_patch_handler(http_request_t *req, http_response_t *res) {
    DEBUG("HELLO %s HANDLER", req->method);
    res->status_code = HTTP_RESPONSE_STATUS_OK;

    const char *body = "{\"hello_from\": \"patch\"}";
    int body_len = safe_strlen(body);
    set_http_body(res, body);
    DEBUG("res body: %s", res->body);

    char content_len[HTTP_MAX_CONTENT_LENGTH]; // TODO replace with constant
    snprintf(content_len, sizeof(content_len), "%zu", body_len);

    add_http_header(res, HeaderNames[HTTP_HEADER_CONTENT_LENGTH], content_len);
    add_http_header(res, HeaderNames[HTTP_HEADER_CONTENT_TYPE], ContentTypes[HTTP_CONTENT_TYPE_JSON]);
}

void hello_delete_handler(http_request_t *req, http_response_t *res) {
    DEBUG("HELLO %s HANDLER", req->method);

    // print out the path params and query params
    if(req->query_params != NULL){
        for (kv_t *p = req->query_params; p; p = p->next)
            INFO("query params: key='%s'  value='%s'\n", p->key, p->value);
    }
    if(req->path_params != NULL){
        for (kv_t *p = req->path_params; p; p = p->next)
            INFO("path params:  %s = %s\n", p->key, p->value);
    }

    res->status_code = HTTP_RESPONSE_STATUS_OK;

    const char *body = "{\"hello_from\": \"delete\"}";
    int body_len = safe_strlen(body);
    set_http_body(res, body);
    DEBUG("res body: %s", res->body);

    char content_len[HTTP_MAX_CONTENT_LENGTH]; // TODO replace with constant
    snprintf(content_len, sizeof(content_len), "%zu", body_len);

    add_http_header(res, HeaderNames[HTTP_HEADER_CONTENT_LENGTH], content_len);
    add_http_header(res, HeaderNames[HTTP_HEADER_CONTENT_TYPE], ContentTypes[HTTP_CONTENT_TYPE_JSON]);
}

// void hello_options_handler(http_request_t *req, http_response_t *res) {
//     DEBUG("HELLO %s HANDLER", req->method);
//     res->status_code = 200;

//     const char *body = "{\"hello_from\": \"options\"}";
//     int body_len = safe_strlen(body);
//     set_http_body(res, body);
//     DEBUG("res body: %s", res->body);

//     char content_len[HTTP_MAX_CONTENT_LENGTH]; // TODO replace with constant
//     snprintf(content_len, sizeof(content_len), "%zu", body_len);

//     add_http_header(res, HeaderNames[HTTP_HEADER_CONTENT_LENGTH], content_len);
//     add_http_header(res, HeaderNames[HTTP_HEADER_CONTENT_TYPE], ContentTypes[HTTP_CONTENT_TYPE_JSON]);
// }

// void hello_trace_handler(http_request_t *req, http_response_t *res) {
//     DEBUG("HELLO %s HANDLER", req->method);
//     res->status_code = 200;

//     const char *body = "{\"hello_from\": \"trace\"}";
//     int body_len = safe_strlen(body);
//     set_http_body(res, body);
//     DEBUG("res body: %s", res->body);

//     char content_len[HTTP_MAX_CONTENT_LENGTH]; // TODO replace with constant
//     snprintf(content_len, sizeof(content_len), "%zu", body_len);

//     add_http_header(res, HeaderNames[HTTP_HEADER_CONTENT_LENGTH], content_len);
//     add_http_header(res, HeaderNames[HTTP_HEADER_CONTENT_TYPE], ContentTypes[HTTP_CONTENT_TYPE_JSON]);
// }

// void hello_connect_handler(http_request_t *req, http_response_t *res) {
//     DEBUG("HELLO %s HANDLER", req->method);
//     res->status_code = 200;

//     const char *body = "{\"hello_from\": \"connect\"}";
//     int body_len = safe_strlen(body);
//     set_http_body(res, body);
//     DEBUG("res body: %s", res->body);

//     char content_len[HTTP_MAX_CONTENT_LENGTH]; // TODO replace with constant
//     snprintf(content_len, sizeof(content_len), "%zu", body_len);

//     add_http_header(res, HeaderNames[HTTP_HEADER_CONTENT_LENGTH], content_len);
//     add_http_header(res, HeaderNames[HTTP_HEADER_CONTENT_TYPE], ContentTypes[HTTP_CONTENT_TYPE_JSON]);
// }

#endif //  SH_HANDLERS_H
