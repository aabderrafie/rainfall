#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define NODE_COUNT 12

typedef struct {
    uint32_t id;             // offset 0x00
    uint32_t group;          // offset 0x04 (id % 3)
    uint32_t status;         // offset 0x08 (init'd to 0)
    char     name[20];       // offset 0x0c  ("NODE_%04x")
    void   (*handler)(void); // offset 0x20  (set, but never called anywhere seen)
} Node;                      // total size 0x28 (40 bytes)

Node     nodes[NODE_COUNT];
uint32_t node_count;

void default_handler(void)
{
    // Never defined or invoked in the disassembly provided.
    // Field is set in init_nodes() but no call site exists in main/
    // handle_command/process_input/show_node.
}

void init_nodes(void)
{
    for (uint32_t i = 0; i < NODE_COUNT; i++) {
        nodes[i].id     = i;
        nodes[i].group  = i % 3;
        nodes[i].status = 0;
        snprintf(nodes[i].name, 0x10, "NODE_%04x", i * 0x1a2b);
        nodes[i].handler = default_handler;
    }
    node_count = NODE_COUNT;
}

void print_banner(void)
{
    printf("\x1b[0;35m");
    puts("  [NEUROMANCER] I am the land of the dead.");
    puts("  [NEUROMANCER] You should not be here.");
    printf("\x1b[0m");
}

void info_leak(void)
{
    printf("[NEUROMANCER] puts@libc: %p\n", puts);
}

void console_handshake(void)
{
    char buf[72];

    printf("[NEUROMANCER] Console handle: ");
    fflush(stdout);

    if (fgets(buf, 0x40, stdin) != NULL) {
        printf("[NEUROMANCER] Trace echo: ");
        printf(buf);              // BUG: format string bug, user input as format
    }
}

void show_node(uint32_t id)
{
    if (id < node_count) {
        printf("[NEUROMANCER] Node %u: %s type=%u flags=%08x\n",
               nodes[id].id, nodes[id].name, nodes[id].group, nodes[id].status);
    }
}

void process_input(void)
{
    // One 136-byte stack buffer; Ghidra split it into a 5-byte prefix
    // and a 131-byte remainder because of how the two halves get used.
    char input[136];
    uint32_t i;

    printf("[NEUROMANCER] Interface: ");
    fflush(stdout);
    gets(input);                  // BUG: unbounded read into 136-byte buffer

    if (strncmp(input, "NODE:", 5) == 0) {
        unsigned long node_id = strtoul(input + 5, NULL, 10);
        show_node((uint32_t)node_id);
    }
    else if (strncmp(input, "LIST", 4) == 0) {
        for (i = 0; i < node_count; i++)
            show_node(i);
    }
    else {
        puts("[NEUROMANCER] Unknown command.");
    }
}

void handle_command(void)
{
    info_leak();
    console_handshake();
    process_input();
}

int main(void)
{
    init_nodes();
    print_banner();
    handle_command();
    return 0;
}