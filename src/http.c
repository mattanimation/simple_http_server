#include "http.h"


void print_headers(http_header_t *headers, const u16 header_count) {
    for (size_t i = 0; i < header_count; i++) {
        INFO("%s: %s", headers[i].key, headers[i].value);
    }
}

// kv_t* get_query_params(http_request_t *request){
//     kv_t *params = parse_query(request->path);
//     //free_kv_list(params);
//     return params;
// }

u8 get_query_params(http_request_t *request) {
    char *req_path = NULL;
    char *query_path = NULL;
    if (split_url(request, &req_path, &query_path) != 0) {
        return FALSE;                 /* allocation failure */
    }
    request->path_params = parse_query(query_path);

    if(req_path != NULL)
        free(req_path);
    if(query_path != NULL)
        free(query_path);

    return TRUE;
}

/* --------------------------------------------------------------
   match_route:
   *template*   – e.g. "/api/v1/users/:id"
   *request*    – raw request‑path (should not include "?…" query part)
   *params_out – receives linked list of captured path parameters
   Returns TRUE if the request matches the template.
   -------------------------------------------------------------- */
u8 match_route(const char *template, const char *request, kv_t *params_out) {
    DEBUG("matching route | template: %s  | request: %s", template, request);

    // Duplicate template (unchanged)
    char *tmpl_buf = strdup(template);
    if (!tmpl_buf) {
        return FALSE;
    }

    // Tokenise both sides
    char **tmpl_tok = NULL, **req_tok = NULL;
    size_t tmpl_cnt = split_path(tmpl_buf, &tmpl_tok);
    size_t req_cnt  = split_path(request,  &req_tok);

    u8 ok = TRUE;
    kv_t *head = NULL, *tail = NULL;

    DEBUG("tmpl_cnt: %d", tmpl_cnt);
    DEBUG("tmpl_cnt: %d", req_cnt);

    // make sure same number of tokens
    if (tmpl_cnt != req_cnt) {
        ok = FALSE;
    } else {
        for (size_t i = 0; i < tmpl_cnt && ok; ++i) {
            const char *t = tmpl_tok[i];
            const char *r = req_tok[i];
            DEBUG("t: %s r: %s", t, r);

            // look to see if the pattern identifier is present
            // and coresponding token isn't null term
            if (t[0] == ':' && t[1] != '\0') {
                const char *name = t + 1;         /* strip leading ':' */
                kv_t *node = kv_new(name, r);
                if (!head) head = tail = node;
                else { tail->next = node; tail = node; }
            } else if (strcmp(t, r) != 0) {
                DEBUG("segment mismatch");
                ok = FALSE;
            }
        }
    }

    if(head == NULL){
        ok = FALSE;
    }

    // cleanup
    DEBUG("cleanup");
    free(tmpl_buf);
    free(tmpl_tok);
    free(req_tok);
    DEBUG("ok? %d", ok);
    if (ok == FALSE) {
        if(head != NULL){
            kv_free(head);
        }
    } else {
        DEBUG("all good");
        INFO("%zu", params_out);
        INFO("%zu", head);
        if(head == NULL){
            WARN("HEAD IS NULL");
        }
        params_out = head;        /* caller now owns the list */
        INFO("%zu", params_out);
        INFO("%zu", head);
        /* *query_out already points at the raw query string (or NULL) */
    }
    return ok;
}

void parse_url(http_request_t *request, const char *route_template) {


    // split the url at domain / host
    // for first half:
    // extract protocol
    // extract port if there
    // for second half:
    // split at ? for queries
    // for first half:
    // extract path params
    // for second half:
    // parse queries
    // parse any # 

    kv_t *path_params = NULL;
    kv_t *query_params = NULL;

    //const char *route_tpl = "/api/v1/users/:id";
    //const char *incoming   = "/api/v1/users/42";
    //if (match_route(route_tpl, incoming, &params)) {
    
    //extract query params
    //query_params = get_query_params(request);
    get_query_params(request);
    // if(query_params != NULL){
    //     print_kv(&query_params);
    // }

    // extract path params 
    u8 path_template_match = match_route(route_template, request->path, &path_params);
    if(path_template_match) {
        printf("Route matched!\n");
        request->path_params = path_params;
        for (kv_t *p = path_params; p; p = p->next)
            printf("  %s = %s\n", p->key, p->value);
    } else {
        printf("No match.\n");
    }

    // be sure to free
    kv_free(path_params);
    kv_free(query_params);
}

http_parse_e parse_http_headers(const char *raw_request, http_request_t *request) {
    const char *line_start = strstr(raw_request, "\r\n");
    if(!line_start) return HTTP_PARSE_INVALID;

    line_start += 2;
    while(line_start && *line_start && *line_start != '\r' && *line_start != '\n') {
        const char *line_end = strstr(line_start, "\r\n");
        if(!line_end) break;

        size_t line_length = line_end - line_start;
        char line[HTTP_HEADER_LINE_MAX_LEN] = {0};
        strncpy(line, line_start, line_length);

        char *colon_pos = strchr(line, ':');
        if(colon_pos) {
            *colon_pos = '\0';
            const char *key = line;
            const char *value = colon_pos + 1;

            while(*value == ' ') value++; // skip leading spaces

            request->headers = realloc(request->headers, sizeof(http_header_t) * (request->header_count + 1));
            if(!request->headers) {
                perror("Failed to allocate memory for headers");
                exit(EXIT_FAILURE);
            }
            strncpy(request->headers[request->header_count].key, key, sizeof(request->headers[request->header_count].key) -1);
            strncpy(request->headers[request->header_count].value, value, sizeof(request->headers[request->header_count].value) -1);
            
            request->header_count++;
        }

        line_start = line_end + 2;
    }

    return HTTP_PARSE_OK;
}

void free_http_request(http_request_t *request) {
    if(request->headers != NULL) {
        free(request->headers);
        request->headers = NULL;
        request->header_count = 0;
    }

    if(request->path_params != NULL) {
        kv_free(request->path_params);
        request->path_params = NULL;
    }
    if(request->query_params != NULL) {
        kv_free(request->query_params);
        request->query_params = NULL;
    }
    
}

http_parse_e parse_http_request(const char *raw_request, http_request_t *request) {
    INFO("=== parse_http_request: %s ===", request->buffer);
    if(sscanf(request->buffer, "%7s %2047s %15s", request->method, request->path, request->protocol) != 3) {
        return HTTP_PARSE_INVALID;
    }

    // decode path here?
    url_decode(&request->path);
    
    for(u8 i=0; i < HTTP_METHOD_MAX; i++){
        if(strcmp(request->method, MethodNames[i]) == 0){
            request->method_e = i; // HTTP_METHOD_X
            break;
        }    
    }
    
    if(parse_http_headers(raw_request, request) != HTTP_PARSE_OK){
        ERROR("Failed to read or parse HTTP headers.");
        return HTTP_PARSE_INVALID;
    }

    return HTTP_PARSE_OK;
}

http_parse_e read_http_request(int socket_fd, http_request_t *request) {
    INFO("=== reading http request === ");
    ssize_t bytes_read = read(socket_fd, request->buffer, sizeof(request->buffer) - 1);

    if(bytes_read <= 0){
        ERROR("Failed to read bytes from socket.");
        return HTTP_PARSE_INVALID;
    }

    request->buffer[bytes_read] = '\0'; // add null term
    
    if(parse_http_request(request->buffer, request) != HTTP_PARSE_OK){
        ERROR("Failed to read or parse HTTP request.");
        return HTTP_PARSE_INVALID;
    }
    
    return HTTP_PARSE_OK;
}

void send_http_response(int client_fd, const http_response_t *response) {
    INFO("=== Sending HTTP resonse. ===");
    size_t response_length = 0;
    char *response_data = response_to_buffer(response, &response_length);
    DEBUG("response: %s", response_data);
    DEBUG("Response len to send: %d", response_length);
    size_t total_sent = 0;
    while(total_sent < response_length) {
        ssize_t bytes_sent = send(client_fd, response_data + total_sent, response_length - total_sent, 0);
        INFO("sent bytes: %d", bytes_sent);
        if(bytes_sent < 0) {
            perror("Failed to send response");
            break;
        }
        total_sent += bytes_sent;
    }
    free(response_data);
}

void init_http_response(http_response_t *response) {
    response->status_code = 200;
    strncpy(response->reason_phrase, "OK", sizeof(response->reason_phrase) -1);
    response->headers = NULL;
    response->header_count = 0;
    response->body = NULL;
    response->body_length = 0;
}

void free_http_response(http_response_t *response) {
    free(response->headers);
    response->headers = NULL;
    response->header_count = 0;
}

void add_http_header(http_response_t *response, const char *key, const char *value) {
    DEBUG("=== add_http_header: %s: %s ===", key, value );
    // resize the headers array
    response->headers = realloc(response->headers, sizeof(http_header_t) *(response->header_count +1));
    if(!response->headers){
        perror("Failed to allocate memory for headers");
        exit(EXIT_FAILURE);
    }
    strncpy(response->headers[response->header_count].key, key, sizeof(response->headers[response->header_count].key) - 1);
    strncpy(response->headers[response->header_count].value, value, sizeof(response->headers[response->header_count].value) - 1);
    response->header_count++;
    
    DEBUG("HEADER count: %d", response->header_count);
}

void set_http_body(http_response_t *response, const char *body) {

    if(!response) return;

    // clear to be sure
    if(response->body != NULL) {
        DEBUG("clearing body")
        free(response->body);
        response->body = NULL;
        response->body_length = 0;
    }

    size_t len = safe_strlen(body); // size not counting null term
    DEBUG("body len: %d", len);
    char *tmp = realloc(response->body, len + 1);
    if (!tmp) {
        perror("Failed to allocate memory for body");
        exit(EXIT_FAILURE);
    }
    response->body = tmp;
    DEBUG("tmp: %s", tmp);

    memcpy(response->body, body, len);
    response->body[len] = '\0';
    response->body_length = len;
}

int double_buffer(char **buffer_ptr, size_t *size_ptr) {
    DEBUG("DOUBLE BUFFERing")
    if(!buffer_ptr || !size_ptr){
        return -1;
    }
    
    size_t new_size = (*size_ptr) * 2;
    
    char *tmp = realloc(*buffer_ptr, new_size);
    if(!tmp){
        perror("Failed to allocate memory for double buffer");
        exit(EXIT_FAILURE);
    }
    *buffer_ptr = tmp;
    *size_ptr = new_size;
    
    return 0;
}

char *response_to_buffer(const http_response_t *response, size_t *response_length) {
    size_t buffer_size = HTTP_RESPONSE_BUFFER_LEN;
    char *buffer = malloc(buffer_size);
    if(!buffer){
        perror("Failed to allocate memory for response buffer");
        exit(EXIT_FAILURE);
    }

    // appeand the protocol
    size_t offset = snprintf(buffer, buffer_size, "HTTP/1.1 %d %s\r\n", response->status_code, response->reason_phrase);
    DEBUG("offset: %d", offset);
    DEBUG("header count: %d", response->header_count);
    // append the headers
    for(size_t i=0; i < response->header_count; i++){
        DEBUG("making header: %d", i);
        DEBUG("HEADER: %s: %s", response->headers[i].key, response->headers[i].value);
        // dynamically increase buffer
        size_t header_length = snprintf(NULL, 0, "%s: %s\r\n", response->headers[i].key, response->headers[i].value);
        DEBUG("header len: %d", header_length);
        while(offset + header_length + 1 > buffer_size){
            double_buffer(&buffer, &buffer_size);
        }
        offset += snprintf(buffer + offset, buffer_size, "%s: %s\r\n", response->headers[i].key, response->headers[i].value);
    }
    
    offset += snprintf(buffer + offset, buffer_size - offset, "\r\n");

    // append the body
    if(response->body){
        DEBUG("Appending body");
        // dynamically increase buffer
        while(offset + response->body_length + 1 > buffer_size){
            double_buffer(&buffer, &buffer_size);
        }
        memcpy(buffer + offset, response->body, response->body_length);
        offset += response->body_length;
    }
    
    *response_length = offset;
    
    return buffer;
}

void sanitize_path(config_t *config, const char *requested_path, char *sanitized_path, size_t buffer_size) {

    snprintf(sanitized_path, buffer_size, "%s%s", config->document_root, requested_path);
    // prevent dir traversal
    if(strstr(sanitized_path, "..")){
        char file_path404[128];
        snprintf(file_path404,
                 sizeof(file_path404),
                 "%s/404.html",
                 config->document_root);
        strncpy(sanitized_path, file_path404, buffer_size -1);
    }
}

void serve_file(config_t *config, const char *path, http_response_t *response) {

    char file_path[128];
    snprintf(file_path,
                sizeof(file_path),
                "%s/%s",
                config->document_root, path);

    DEBUG("Serve file path: %s", file_path);
    FILE *file = fopen(file_path, "rb+");
    if(!file) {
        WARN("404 - file not found");
        response->status_code = 404;
        strncpy(response->reason_phrase, "Not Found", sizeof(response->reason_phrase) -1);
        // set_http_body(response, "<html><body><h1>404 Not Found</h1></body></html>");
        serve_file(config, "404.html", response);
        return;
    }
    // find out size
    fseek(file, 0, SEEK_END);
    size_t file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    // alloc mem for the file
    char *file_content = malloc(file_size + 1);
    if(!file_content){
        perror("Failed to allocate memory for file content");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    // read in the file
    fread(file_content, 1, file_size, file);
    fclose(file);
    file_content[file_size] = '\0'; // add null term

    DEBUG("FILE CONTENTS: %s", file_content);

    // set some sort of basic content type based on ext
    // TODO this should actually open the file and look at header to know actual file content type
    for(u8 i=0; i < MIME_TYPE_MAX; i++){
        if(strstr(path, MimeExts[i])){ //TODO add the . back in
            add_http_header(response, HeaderNames[HTTP_HEADER_CONTENT_TYPE], MimeValues[i]);
            break;
        }
    }

    // add content length
    char content_length[32]; // TODO replace with constant
    snprintf(content_length, sizeof(content_length), "%zu", file_size);
    add_http_header(response, HeaderNames[HTTP_HEADER_CONTENT_LENGTH], content_length);

    set_http_body(response, file_content);

    free(file_content);

}

