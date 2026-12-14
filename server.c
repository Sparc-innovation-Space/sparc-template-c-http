/* A minimal HTTP server in C for SPARC Cloud: /healthz for the platform, / for a page.
 * Standard C and POSIX sockets only. One connection at a time, which is enough to start. */
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

static const char *PAGE =
    "<!doctype html><html lang=\"en\"><head><meta charset=\"utf-8\"><title>C on SPARC Cloud</title></head>"
    "<body><h1>Hello from C</h1><p>Edit server.c, commit, and push to deploy.</p></body></html>";

static void respond(int fd, const char *status, const char *type, const char *body) {
    char head[256];
    int n = snprintf(head, sizeof head,
                     "HTTP/1.1 %s\r\nContent-Type: %s\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n",
                     status, type, strlen(body));
    (void)write(fd, head, (size_t)n);
    (void)write(fd, body, strlen(body));
}

static void handle(int fd) {
    char buf[2048];
    ssize_t got = read(fd, buf, sizeof buf - 1);
    if (got <= 0) return;
    buf[got] = '\0';
    if (strncmp(buf, "GET /healthz ", 13) == 0) {
        respond(fd, "200 OK", "text/plain; charset=utf-8", "ok\n");
    } else if (strncmp(buf, "GET / ", 6) == 0) {
        respond(fd, "200 OK", "text/html; charset=utf-8", PAGE);
    } else {
        respond(fd, "404 Not Found", "text/plain; charset=utf-8", "not found\n");
    }
}

int main(void) {
    const char *port_text = getenv("PORT");
    int port = port_text ? atoi(port_text) : 8080;

    int server = socket(AF_INET, SOCK_STREAM, 0);
    if (server < 0) { perror("socket"); return 1; }
    int on = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &on, sizeof on);

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof addr);
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons((unsigned short)port);
    if (bind(server, (struct sockaddr *)&addr, sizeof addr) < 0) { perror("bind"); return 1; }
    if (listen(server, 16) < 0) { perror("listen"); return 1; }
    fprintf(stderr, "listening on port %d\n", port);

    for (;;) {
        int fd = accept(server, NULL, NULL);
        if (fd < 0) continue;
        handle(fd);
        close(fd);
    }
}
