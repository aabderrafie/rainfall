#include <stdio.h>
#include <string.h>
#include <stdint.h>

#define MAX_SESSIONS 4

typedef struct {
    uint32_t magic;         // offset 0x00
    uint32_t size;          // offset 0x04
    uint32_t level;         // offset 0x08
    char     label[16];     // offset 0x0c
    char     secret[256];   // offset 0x1c  (vault "contents")
} Vault;                    // total size 0x11c (284 bytes)

typedef struct {
    uint32_t id;             // offset 0x00
    uint32_t privilege;      // offset 0x04 (0 normal, 0xff root)
    uint32_t active;         // offset 0x08
    char     token[32];      // offset 0x0c
} Session;                   // total size 0x2c (44 bytes)

Vault    vault;
Session  sessions[MAX_SESSIONS];
uint32_t session_count;

// Referenced but not included in what you pasted
extern const char DAT_00402018[];   // source string copied into vault.secret

void init_vault(void)
{
    vault.magic = 0xcafebabe;
    vault.size  = 0x200;
    vault.level = 3;
    strncpy(vault.label, "T-A_VAULT", 15);
    memset(vault.secret, 0, 256);
    strncpy(vault.secret, DAT_00402018, 255);
}

void init_sessions(void)
{
    memset(sessions, 0, sizeof(sessions));
}

void print_banner(void)
{
    printf("\x1b[0;31m");
    puts("  [TESSIER-ASHPOOL SA] This system is beyond you.");
    puts("  [T-A] Final authentication required.");
    printf("\x1b[0m");
}

void format_log(void)
{
    char tag[40];

    printf("[T-A] Session tag: ");
    fflush(stdout);
    fgets(tag, 0x20, stdin);
    tag[strcspn(tag, "\n")] = '\0';

    printf("[T-A] Tag accepted: ");
    printf(tag);                  // BUG: format string bug, user input as format
    putchar('\n');
}

uint32_t create_session(char *token)
{
    if (session_count < MAX_SESSIONS) {
        Session *s = &sessions[session_count];
        s->id        = session_count;
        s->privilege = 0;
        s->active    = 1;
        strncpy(s->token, token, 31);

        uint32_t idx = session_count;
        session_count++;
        return idx;
    }
    return 0xffffffff;
}

void authenticate(void)
{
    char token[72];

    printf("[T-A] Authentication token: ");
    fflush(stdout);
    gets(token);                  // BUG: unbounded read into 72-byte buffer

    uint32_t idx = create_session(token);

    if ((int)idx < 0) {
        puts("[T-A] Session limit reached.");
        return;
    }

    if (strncmp(token, "TA_ROOT_", 8) == 0) {
        sessions[idx].privilege = 0xff;
        printf("[T-A] Root access granted. Session %d.\n", idx);
        printf("[T-A] Vault: %s\n", vault.secret);
    } else {
        printf("[T-A] Access denied. Session %d terminated.\n", idx);
        sessions[idx].active = 0;
    }
}

int main(void)
{
    init_vault();
    init_sessions();
    print_banner();
    format_log();
    authenticate();
    return 0;
}