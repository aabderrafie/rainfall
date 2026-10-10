#include <stdio.h>
#include <stdint.h>

#define MAX_PACKETS   0x20
#define MAX_FRAME     0x40
#define HEADER_MAGIC  0xDEADBEEF   // Ghidra shows it as -0x21524111

// What read_header() fills in (12 bytes on the stack)
typedef struct {
    uint32_t magic;        // offset 0x00
    uint16_t count;        // offset 0x04
    uint16_t block_size;   // offset 0x06
    uint32_t checksum;     // offset 0x08 (filled in later by process_packet)
} PacketHeader;

// What gets stored in the global table (24 bytes)
typedef struct {
    uint32_t magic;        // offset 0x00
    uint16_t count;        // offset 0x04
    uint16_t block_size;   // offset 0x06
    uint32_t checksum;     // offset 0x08
    uint32_t _pad;         // offset 0x0c
    uint64_t reserved;     // offset 0x10 (always set to 0)
} Packet;                  // total size 0x18

Packet   packets[MAX_PACKETS];
uint32_t packet_count;

void print_banner(void)
{
    printf("\x1b[0;36m");
    puts("  [THE SPRAWL] BostonAtlantaNewYork online.");
    puts("  [SPRAWL] Packet relay node v4.2");
    printf("\x1b[0m");
}

void route_tag(void)
{
    char tag[136];

    printf("[SPRAWL] Route tag: ");
    fflush(stdout);

    if (fgets(tag, 0x80, stdin) != NULL) {
        printf("[SPRAWL] Routing via ");
        printf(tag);                 // BUG: user input used as the format string
        fflush(stdout);
    }
}

int read_header(PacketHeader *hdr)
{
    printf("[SPRAWL] Header (hex): ");
    fflush(stdout);

    // Reads: magic count block_size, all in hex
    if (scanf("%x %hx %hx", &hdr->magic, &hdr->count, &hdr->block_size) == 3) {
        if (hdr->magic == HEADER_MAGIC)
            return 0;
    }
    return -1;
}

uint32_t calc_checksum(const unsigned char *data, unsigned long len)
{
    uint32_t sum = 0;
    for (unsigned long i = 0; i < len; i++)
        sum += data[i];
    return sum;
}

void process_packet(void)
{
    PacketHeader hdr;
    unsigned char buf[72];

    if (read_header(&hdr) < 0) {
        puts("[SPRAWL] Invalid header.");
        return;
    }

    // uint16 multiplication: result is truncated to 16 bits
    uint16_t total = (uint16_t)(hdr.block_size * hdr.count);

    if (total > MAX_FRAME) {
        puts("[SPRAWL] Frame too large for relay buffer.");
        return;
    }

    printf("[SPRAWL] Transmit (%u bytes): ", total);
    fflush(stdout);
    getchar();                          // swallow the leftover newline

    fread(buf, 1, hdr.count, stdin);    // BUG: reads 'count' bytes, not 'total'

    if (total > MAX_FRAME)              // dead code, already checked above
        total = MAX_FRAME;

    hdr.checksum = calc_checksum(buf, total);

    if (packet_count < MAX_PACKETS) {
        Packet *p   = &packets[packet_count];
        p->magic      = hdr.magic;
        p->count      = hdr.count;
        p->block_size = hdr.block_size;
        p->checksum   = hdr.checksum;
        p->reserved   = 0;
        packet_count++;
    }

    // Note: prints packet_count - 1 even if the table was full and nothing was stored
    printf("[SPRAWL] Packet %u received. Checksum: %08x\n",
           packet_count - 1, hdr.checksum);
}

void dump_packets(void)
{
    for (uint32_t i = 0; i < packet_count; i++) {
        printf("[SPRAWL] Packet %u: count=%u block_size=%u checksum=%08x\n",
               i, packets[i].count, packets[i].block_size, packets[i].checksum);
    }
}

int main(void)
{
    print_banner();
    route_tag();
    process_packet();
    dump_packets();
    return 0;
}