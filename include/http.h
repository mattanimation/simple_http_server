#ifndef SD_HTTP_H
#define SD_HTTP_H

#include "main.h"
#include "utils.h"
#include "config.h"

#define HTTP_MAX_REQUEST_LEN 8192*4
// max 7 chars for HTTP methods (GET, POST, etc) + null terminator char
#define HTTP_METHOD_MAX_LEN 8
// based on practical limits for request URIs
#define HTTP_PATH_MAX_LEN 20148
// max len for protocol versions
#define HTTP_PROTOCOL_MAX_LEN 16
#define HTTP_HEADERS_MAX_LEN 1024
#define HTTP_HOST_MAX_LEN 1024
#define HTTP_BODY_MAX_LEN 4096

#define HTTP_HEADER_LINE_MAX_LEN 1024
#define HTTP_HEADER_KEY_MAX_LEN 256
#define HTTP_HEADER_VALUE_MAX_LEN 512

#define HTTP_RESPONSE_BUFFER_LEN 1024
//  max size of the value sent with content-length header
#define HTTP_MAX_CONTENT_LENGTH 64

typedef enum {
    HTTP_PARSE_OK,
    HTTP_PARSE_INVALID,
} http_parse_e;

typedef enum {
    HTTP_OK,
    HTTP_BAD_REQUEST,
    HTTP_NOT_IMPLEMENTED,
    HTTP_VERSION_NOT_SUPPORTED
} http_status_e;

/**
 * @ref: https://developer.mozilla.org/en-US/docs/Web/HTTP/Reference/Methods
 */
typedef enum {
    HTTP_METHOD_GET,
    HTTP_METHOD_HEAD,
    HTTP_METHOD_POST,
    HTTP_METHOD_PUT,
    HTTP_METHOD_PATCH,
    HTTP_METHOD_DELETE,
    HTTP_METHOD_TRACE,
    HTTP_METHOD_OPTIONS,
    HTTP_METHOD_CONNECT,

    HTTP_METHOD_MAX
} http_method_e;

static const char *const MethodNames[HTTP_METHOD_MAX] = {
    [HTTP_METHOD_GET] = "GET",
    [HTTP_METHOD_HEAD] = "HEAD",
    [HTTP_METHOD_POST] = "POST",
    [HTTP_METHOD_PUT] = "PUT",
    [HTTP_METHOD_PATCH] = "PATCH",
    [HTTP_METHOD_DELETE] = "DELETE",
    [HTTP_METHOD_TRACE] = "TRACE",
    [HTTP_METHOD_OPTIONS] = "OPTIONS",
    [HTTP_METHOD_CONNECT] = "CONNECT"
};


/**
 * TODO
 * text/html                             html htm shtml;
    text/css                              css;
    text/xml                              xml rss;
    image/gif                             gif;
    image/jpeg                            jpeg jpg;
    application/x-javascript              js;
    text/plain                            txt;
    text/x-component                      htc;
    text/mathml                           mml;
    image/png                             png;
    image/svg+xml                         svg svgz;
    image/x-icon                          ico;
    image/x-jng                           jng;
    image/vnd.wap.wbmp                    wbmp;
    application/java-archive              jar war ear;
    application/mac-binhex40              hqx;
    application/pdf                       pdf;
    application/x-cocoa                   cco;
    application/x-java-archive-diff       jardiff;
    application/x-java-jnlp-file          jnlp;
    application/x-makeself                run;
    application/x-perl                    pl pm;
    application/x-pilot                   prc pdb;
    application/x-rar-compressed          rar;
    application/x-redhat-package-manager  rpm;
    application/x-sea                     sea;
    application/x-shockwave-flash         swf;
    application/x-stuffit                 sit;
    application/x-tcl                     tcl tk;
    application/x-x509-ca-cert            der pem crt;
    application/x-xpinstall               xpi;
    application/zip                       zip;
    application/octet-stream              deb;
    application/octet-stream              bin exe dll;
    application/octet-stream              dmg;
    application/octet-stream              eot;
    application/octet-stream              iso img;
    application/octet-stream              msi msp msm;
    audio/mpeg                            mp3;
    audio/ogg                             oga ogg;
    audio/wav                             wav;
    audio/x-realaudio                     ra;
    video/mp4                             mp4;
    video/mpeg                            mpeg mpg;
    video/ogg                             ogv;
    video/quicktime                       mov;
    video/webm                            webm;
    video/x-flv                           flv;
    video/x-msvideo                       avi;
    video/x-ms-wmv                        wmv;
    video/x-ms-asf                        asx asf;
    video/x-mng                           mng;
*/
typedef enum {
    MIME_TYPE_HTML,
    MIME_TYPE_CSS,
    MIME_TYPE_JS,
    MIME_TYPE_JPG,
    MIME_TYPE_PNG,
    MIME_TYPE_SVG,

    MIME_TYPE_MAX
} mime_e;

static const char *const MimeValues[MIME_TYPE_MAX] = {
    [MIME_TYPE_HTML] = "text/html",
    [MIME_TYPE_CSS] = "text/css",
    [MIME_TYPE_JS] = "application/x-javascript",
    [MIME_TYPE_JPG] = "image/jpeg",
    [MIME_TYPE_PNG] = "image/png",
    [MIME_TYPE_SVG] = "image/svg+xml",
};
static const char *const MimeExts[MIME_TYPE_MAX] = {
    [MIME_TYPE_HTML] = "html",
    [MIME_TYPE_CSS] = "css",
    [MIME_TYPE_JS] = "js",
    [MIME_TYPE_JPG] = "jpg",
    [MIME_TYPE_PNG] = "png",
    [MIME_TYPE_SVG] = "svg",
};

/**
 * @ref: https://developer.mozilla.org/en-US/docs/Web/HTTP/Reference/Headers
 */
typedef enum {
    // representation headers
    // simple headers
    // request headers
    // response headers
    // payload headers
    HTTP_HEADER_ACCEPT,
    
    HTTP_HEADER_CONTENT_LENGTH,
    HTTP_HEADER_CONTENT_TYPE,
    HTTP_HEADER_CONTENT_ENCODING,
    HTTP_HEADER_CONTENT_LANGUAGE,
    HTTP_HEADER_CONTENT_LOCATION,
    HTTP_HEADER_CONNECTION,
    
    HTTP_HEADER_MAX
} http_header_e;

static const char *const HeaderNames[HTTP_HEADER_MAX] = {
    [HTTP_HEADER_ACCEPT] = "Accept",
    [HTTP_HEADER_CONTENT_LENGTH] = "Content-Length",
    [HTTP_HEADER_CONTENT_TYPE] = "Content-Type",
    [HTTP_HEADER_CONTENT_ENCODING] = "Content-Encoding",
    [HTTP_HEADER_CONTENT_LANGUAGE] = "Content-Language",
    [HTTP_HEADER_CONTENT_LOCATION] = "Content-Location",
    [HTTP_HEADER_CONNECTION] = "Connection",
};

typedef enum {
    HTTP_CONTENT_TYPE_JSON,
    HTTP_CONTENT_TYPE_TEXT,
    HTTP_CONTENT_TYPE_FORM_DATA,

    HTTP_CONTENT_MAX
} http_content_e;

static const char *const ContentTypes[HTTP_HEADER_MAX] = {
    [HTTP_CONTENT_TYPE_JSON] = "application/json",
    [HTTP_CONTENT_TYPE_TEXT] = "text/html",
    [HTTP_CONTENT_TYPE_FORM_DATA] = "multipart/form-data"
};

typedef enum {
    HTTP_RESPONSE_STATUS_OK = 200,

    HTTP_STATUS_MAX
} http_response_status_e;


typedef struct {
    char key[HTTP_HEADER_KEY_MAX_LEN];
    char value[HTTP_HEADER_VALUE_MAX_LEN];
} http_header_t;

typedef struct {
    char method[HTTP_METHOD_MAX_LEN];
    http_method_e method_e;
    char path[HTTP_PATH_MAX_LEN];   
    char protocol[HTTP_PROTOCOL_MAX_LEN];
    char body[HTTP_BODY_MAX_LEN];
    char buffer[HTTP_MAX_REQUEST_LEN];
    char host[HTTP_HOST_MAX_LEN];
    http_header_t *headers;
    size_t header_count;
    kv_t *path_params;
    kv_t *query_params;
} http_request_t;

typedef struct {
    u16 status_code;            // Numeric status code (200,400, etc.)
    char reason_phrase[64];     // text explainatino of the status (e.g, "OK", "Not Found")
    char *body;                 // response body of content (array of chars)
    size_t body_length;         // length of the response body
    http_header_t *headers;     // array of headers
    size_t header_count;        // number of headers
} http_response_t;


http_parse_e read_http_request(int socket_fd, http_request_t *request);
void send_http_response(int client_fd, const http_response_t *response);
http_parse_e parse_http_request(const char *raw_request, http_request_t *request);
http_parse_e parse_http_headers(const char *raw_request, http_request_t *request);
void free_http_request(http_request_t *request);
void init_http_response(http_response_t *response);
void free_http_response(http_response_t *response);
void add_http_header(http_response_t *response, const char *key, const char *value);
void set_http_body(http_response_t *response, const char *body);
char *response_to_buffer(const http_response_t *response, size_t *response_length);


void free_kv_list(kv_t *head);
// kv_t* get_query_params(http_request_t *request);
u8 get_query_params(http_request_t *request);
u8 match_route(const char *template, const char *request, kv_t *params_out);
void parse_url(http_request_t *request, const char *route_template);


void sanitize_path(config_t *config, const char *requested_path, char *sanitized_path, size_t buffer);
void serve_file(config_t *config, const char *path, http_response_t *response);

// utils
void print_headers(http_header_t *headers, const u16 header_count);

#endif // HTTP_H
