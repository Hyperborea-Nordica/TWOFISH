#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "std_defs.h"

#define BLOCK_SIZE 16

static int parse_hex(const char *hex, uint8_t *out, size_t out_len) {
    size_t len = strlen(hex);
    if (len % 2 != 0) return -1;
    size_t bytes = len / 2;
    if (bytes > out_len) return -1;
    for (size_t i = 0; i < bytes; ++i) {
        unsigned int v;
        if (sscanf(hex + 2 * i, "%2x", &v) != 1) return -1;
        out[i] = (uint8_t)v;
    }
    if (bytes < out_len) {
        memset(out + bytes, 0, out_len - bytes);
    }
    return (int)bytes;
}

static void xor_block(uint8_t *dst, const uint8_t *src) {
    for (int i = 0; i < BLOCK_SIZE; ++i) dst[i] ^= src[i];
}

static void u8_to_u32_block(const uint8_t in[BLOCK_SIZE], u4byte out[4]) {
    for (int i = 0; i < 4; ++i) {
        out[i] = ((u4byte)in[4*i]) | ((u4byte)in[4*i+1] << 8) | ((u4byte)in[4*i+2] << 16) | ((u4byte)in[4*i+3] << 24);
    }
}

static void u32_to_u8_block(const u4byte in[4], uint8_t out[BLOCK_SIZE]) {
    for (int i = 0; i < 4; ++i) {
        u4byte v = in[i];
        out[4*i]   = (uint8_t)(v & 0xFF);
        out[4*i+1] = (uint8_t)((v >> 8) & 0xFF);
        out[4*i+2] = (uint8_t)((v >> 16) & 0xFF);
        out[4*i+3] = (uint8_t)((v >> 24) & 0xFF);
    }
}

static void print_usage(void) {
    fprintf(stderr,
        "Twofish CLI (CBC/PKCS7)\n"
        "Usage:\n"
        "  twofish enc -k <hexkey> [-iv <hexiv>] -i <in> -o <out>\n"
        "  twofish dec -k <hexkey> [-iv <hexiv>] -i <in> -o <out>\n"
        "Notes:\n"
        "  - Key sizes supported: 128/192/256 bits (16/24/32 bytes hex)\n"
        "  - If -iv is omitted, uses all-zero IV (NOT secure; for testing).\n");
}

int main(int argc, char **argv) {
    if (argc < 2) { print_usage(); return 1; }
    int encrypt_mode = -1; // 1 enc, 0 dec
    const char *key_hex = NULL;
    const char *iv_hex = NULL;
    const char *in_path = NULL;
    const char *out_path = NULL;

    if (strcmp(argv[1], "enc") == 0) encrypt_mode = 1;
    else if (strcmp(argv[1], "dec") == 0) encrypt_mode = 0;
    else { print_usage(); return 1; }

    for (int i = 2; i < argc; ++i) {
        if ((strcmp(argv[i], "-k") == 0 || strcmp(argv[i], "--key") == 0) && i+1 < argc) key_hex = argv[++i];
        else if (strcmp(argv[i], "-iv") == 0 && i+1 < argc) iv_hex = argv[++i];
        else if ((strcmp(argv[i], "-i") == 0 || strcmp(argv[i], "--in") == 0) && i+1 < argc) in_path = argv[++i];
        else if ((strcmp(argv[i], "-o") == 0 || strcmp(argv[i], "--out") == 0) && i+1 < argc) out_path = argv[++i];
        else { print_usage(); return 1; }
    }

    if (!key_hex || !in_path || !out_path || encrypt_mode == -1) { print_usage(); return 1; }

    uint8_t key_bytes[32];
    int key_len = parse_hex(key_hex, key_bytes, sizeof(key_bytes));
    if (key_len != 16 && key_len != 24 && key_len != 32) {
        fprintf(stderr, "Invalid key hex length. Use 32/48/64 hex chars.\n");
        return 1;
    }

    uint8_t iv[BLOCK_SIZE];
    memset(iv, 0, sizeof(iv));
    if (iv_hex) {
        int iv_len = parse_hex(iv_hex, iv, sizeof(iv));
        if (iv_len != BLOCK_SIZE) {
            fprintf(stderr, "Invalid IV hex length. Use 32 hex chars.\n");
            return 1;
        }
    }

    FILE *fin = fopen(in_path, "rb");
    if (!fin) { perror("open input"); return 1; }
    FILE *fout = fopen(out_path, "wb");
    if (!fout) { perror("open output"); fclose(fin); return 1; }

    u4byte key_words[8];
    memset(key_words, 0, sizeof(key_words));
    // Map key bytes to little-endian u4byte words
    for (int i = 0; i < key_len/4; ++i) {
        key_words[i] = ((u4byte)key_bytes[4*i]) | ((u4byte)key_bytes[4*i+1] << 8) | ((u4byte)key_bytes[4*i+2] << 16) | ((u4byte)key_bytes[4*i+3] << 24);
    }
    set_key(key_words, (u4byte)(key_len * 8));

    uint8_t inbuf[BLOCK_SIZE];
    uint8_t outbuf[BLOCK_SIZE];
    u4byte in_blk[4], out_blk[4];
    size_t read_bytes;

    if (encrypt_mode) {
        uint8_t prev[BLOCK_SIZE];
        memcpy(prev, iv, BLOCK_SIZE);
        for (;;) {
            read_bytes = fread(inbuf, 1, BLOCK_SIZE, fin);
            if (read_bytes == BLOCK_SIZE) {
                xor_block(inbuf, prev);
                u8_to_u32_block(inbuf, in_blk);
                encrypt(in_blk, out_blk);
                u32_to_u8_block(out_blk, outbuf);
                fwrite(outbuf, 1, BLOCK_SIZE, fout);
                memcpy(prev, outbuf, BLOCK_SIZE);
            } else {
                uint8_t pad = (uint8_t)(BLOCK_SIZE - read_bytes);
                if (read_bytes > 0) memcpy(inbuf + read_bytes, &pad, 1);
                if (read_bytes + 1 < BLOCK_SIZE) memset(inbuf + read_bytes + 1, pad, BLOCK_SIZE - read_bytes - 1);
                if (read_bytes == 0) memset(inbuf, BLOCK_SIZE, BLOCK_SIZE);
                xor_block(inbuf, prev);
                u8_to_u32_block(inbuf, in_blk);
                encrypt(in_blk, out_blk);
                u32_to_u8_block(out_blk, outbuf);
                fwrite(outbuf, 1, BLOCK_SIZE, fout);
                break;
            }
        }
    } else {
        uint8_t prev[BLOCK_SIZE];
        memcpy(prev, iv, BLOCK_SIZE);
        size_t total_written = 0;
        for (;;) {
            read_bytes = fread(inbuf, 1, BLOCK_SIZE, fin);
            if (read_bytes == 0) break;
            if (read_bytes != BLOCK_SIZE) {
                fprintf(stderr, "Ciphertext not a multiple of 16 bytes.\n");
                fclose(fin); fclose(fout); return 1;
            }
            u8_to_u32_block(inbuf, in_blk);
            decrypt(in_blk, out_blk);
            u32_to_u8_block(out_blk, outbuf);
            xor_block(outbuf, prev);
            memcpy(prev, inbuf, BLOCK_SIZE);

            // Peek next block to know if this is last
            long pos = ftell(fin);
            uint8_t peek[1];
            size_t n = fread(peek, 1, 1, fin);
            fseek(fin, pos, SEEK_SET);
            int is_last = (n == 0);
            if (is_last) {
                uint8_t pad = outbuf[BLOCK_SIZE - 1];
                if (pad == 0 || pad > BLOCK_SIZE) {
                    fprintf(stderr, "Invalid padding.\n");
                    fclose(fin); fclose(fout); return 1;
                }
                for (int i = 0; i < pad; ++i) {
                    if (outbuf[BLOCK_SIZE - 1 - i] != pad) {
                        fprintf(stderr, "Invalid padding.\n");
                        fclose(fin); fclose(fout); return 1;
                    }
                }
                fwrite(outbuf, 1, BLOCK_SIZE - pad, fout);
                total_written += BLOCK_SIZE - pad;
                break;
            } else {
                fwrite(outbuf, 1, BLOCK_SIZE, fout);
                total_written += BLOCK_SIZE;
            }
        }
        (void)total_written;
    }

    fclose(fin);
    fclose(fout);
    return 0;
}


