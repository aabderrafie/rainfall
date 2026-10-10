#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>

#define MAX_ROUTES   8
#define RELAY_BUF_SZ 0x200

typedef struct {
    uint32_t id;           // offset 0x00
    uint32_t hops;          // offset 0x04
    char     from[16];     // offset 0x08
    char     via[16];      // offset 0x18
} Route;                   // total size 0x28 (40 bytes)

Route    routing_table[MAX_ROUTES];
uint32_t route_count;

unsigned char relay_buf[RELAY_BUF_SZ];
uint32_t      relay_len;

static const char *banner_line = "  [MAELCUM] Patch up, console cowboy.";

void init_routing(void)
{
    memset(routing_table, 0, sizeof(routing_table));
    memset(relay_buf, 0, sizeof(relay_buf));

    strncpy(routing_table[0].from, "ZION", 15);
    strncpy(routing_table[0].via, "MAELCUM", 15);
    routing_table[0].hops = 1;
    route_count = 1;
}

void print_banner(void)
{
    printf("\x1b[0;33m");
    puts("  [ZION] Maelcum speaks.");
    puts(banner_line);
    printf("\x1b[0m");
}

void add_route(char *from, char *via, uint32_t hops)
{
    if (route_count < MAX_ROUTES) {
        Route *r = &routing_table[route_count];
        strncpy(r->from, from, 15);
        strncpy(r->via, via, 15);
        r->hops = hops;
        r->id   = route_count;
        route_count++;
    }
}

void relay_status(void)
{
    char tag[72];
    long n;

    printf("[MAELCUM] Tag this relay (who's asking?): ");
    fflush(stdout);

    n = read(0, tag, 0x3f);
    if (n < 0)
        n = 0;
    tag[n] = '\0';
    tag[strcspn(tag, "\n")] = '\0';

    printf("[MAELCUM] Logging relay tag: ");
    printf(tag);                  // BUG: format string bug, user input as format
    putchar('\n');
    fflush(stdout);
}

void relay_data(void)
{
    char prefix[6];
    char num_str[34];
    uint32_t n;

    printf("[MAELCUM] Send it: ");
    fflush(stdout);
    read(0, prefix, 0x40);        // reads into prefix+num_str as one 0x40 stack region

    if (strncmp(prefix, "RELAY:", 6) == 0) {
        n = (uint32_t)strtoul(num_str, NULL, 10);

        if (n < RELAY_BUF_SZ) {
            printf("[MAELCUM] Ready for %u bytes: ", n);
            fflush(stdout);

            n = (uint32_t)read(0, relay_buf, n);   // writes into a GLOBAL buffer, not the stack
            relay_len = n;

            printf("[MAELCUM] Relayed %u bytes.\n", n);
        }
    } else {
        puts("[MAELCUM] Unknown command.");
    }
}

void print_routes(void)
{
    for (uint32_t i = 0; i < route_count; i++) {
        printf("[MAELCUM] Route %u: %s via %s (%u hops)\n",
               routing_table[i].id,
               routing_table[i].from,
               routing_table[i].via,
               routing_table[i].hops);
    }
}

int main(void)
{
    init_routing();
    print_banner();

    add_route("FREESIDE", "GATEWAY_3", 3);
    add_route("VILLA_STRAYLIGHT", "TESSIER_GW", 5);

    relay_status();
    relay_data();
    print_routes();

    return 0;
}