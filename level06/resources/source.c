#include <stdio.h>
#include <string.h>

#define VAULT_SIZE 4

typedef struct {
    unsigned int id;          // offset 0x00
    unsigned int clearance;   // offset 0x04
    char label[16];           // offset 0x08
    char entry_name[32];      // offset 0x18
} VaultEntry;                 // total size 0x38 (56 bytes)

VaultEntry vault[VAULT_SIZE];
int access_log_idx;

static unsigned int clearances[VAULT_SIZE] = { /* ... */ };
static const char *labels[VAULT_SIZE]      = { /* ... */ };

void init_vault(void)
{
    for (unsigned int i = 0; i < VAULT_SIZE; i++) {
        vault[i].id        = i;
        vault[i].clearance = clearances[i];
        strncpy(vault[i].label, labels[i], 15);
        snprintf(vault[i].entry_name, 32, "entry_%04x", i * 0x1337);
    }
}

void print_banner(void)
{
    printf("\x1b[0;37m");
    puts("  [VILLA STRAYLIGHT] Access restricted.");
    puts("  [3JANE] Convince me.");
    printf("\x1b[0m");
}

void log_request(void)
{
    char buf[72];

    printf("[3JANE] Request ID: ");
    fflush(stdout);
    fgets(buf, 0x40, stdin);
    buf[strcspn(buf, "\n")] = '\0';

    printf("[3JANE] Logging: ");
    printf(buf);                 // BUG: user input used as the format string
    putchar('\n');

    access_log_idx++;
}

void authenticate(void)
{
    char code[136];

    printf("[3JANE] Access code: ");
    fflush(stdout);
    gets(code);                  // BUG: unbounded read into 136-byte buffer

    if (strncmp(code, "STRAYLIGHT_", 11) == 0) {
        printf("[3JANE] Access granted. Clearance level: %u\n", vault[0].clearance);
    } else {
        puts("[3JANE] Access denied.");
    }
}

void display_vault(void)
{
    puts("[3JANE] Vault status:");
    for (unsigned int i = 0; i < VAULT_SIZE; i++) {
        printf("  [%u] %s clearance=%u\n",
               vault[i].id, vault[i].label, vault[i].clearance);
    }
}

int main(void)
{
    init_vault();
    print_banner();
    log_request();
    authenticate();
    display_vault();
    return 0;
}