#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define MAX_TEXT 512

static const uint8_t IP[64] = {
    58, 50, 42, 34, 26, 18, 10, 2,
    60, 52, 44, 36, 28, 20, 12, 4,
    62, 54, 46, 38, 30, 22, 14, 6,
    64, 56, 48, 40, 32, 24, 16, 8,
    57, 49, 41, 33, 25, 17, 9, 1,
    59, 51, 43, 35, 27, 19, 11, 3,
    61, 53, 45, 37, 29, 21, 13, 5,
    63, 55, 47, 39, 31, 23, 15, 7
};

static const uint8_t FP[64] = {
    40, 8, 48, 16, 56, 24, 64, 32,
    39, 7, 47, 15, 55, 23, 63, 31,
    38, 6, 46, 14, 54, 22, 62, 30,
    37, 5, 45, 13, 53, 21, 61, 29,
    36, 4, 44, 12, 52, 20, 60, 28,
    35, 3, 43, 11, 51, 19, 59, 27,
    34, 2, 42, 10, 50, 18, 58, 26,
    33, 1, 41, 9, 49, 17, 57, 25
};

static const uint8_t E[48] = {
    32, 1, 2, 3, 4, 5,
    4, 5, 6, 7, 8, 9, 
    8, 9,10,11,12,13,
    12,13,14,15,16,17,
    16,17,18,19,20,21,
    20,21,22,23,24,25,
    24,25,26,27,28,29,
    28,29,30,31,32, 1
};

static const uint8_t P[32] = {
    16, 7, 20, 21,
    29, 12, 28, 17,
    1, 15, 23, 26,
    5, 18, 31, 10,
    2, 8, 24, 14,
    32, 27, 3, 9,
    19, 13, 30, 6,
    22, 11, 4, 25
};

static const uint8_t S[8][4][16] = {
    {
        {14, 4, 13, 1, 2, 15, 11, 8, 3, 10, 6, 12, 5, 9, 0, 7},
        {0, 15, 7, 4, 14, 2, 13, 1, 10, 6, 12, 11, 9, 5, 3, 8},
        {4, 1, 14, 8, 13, 6, 2, 11, 15, 12, 9, 7, 3, 10, 5, 0},
        {15, 12, 8, 2, 4, 9, 1, 7, 5, 11, 3, 14, 10, 0, 6, 13}
    },
    {
        {15, 1, 8, 14, 6, 11, 3, 4, 9, 7, 2, 13, 12, 0, 5, 10},
        {3, 13, 4, 7, 15, 2, 8, 14, 12, 0, 1, 10, 6, 9, 11, 5},
        {0, 14, 7, 11, 10, 4, 13, 1, 5, 8, 12, 6, 9, 3, 2, 15},
        {13, 8, 10, 1, 3, 15, 4, 2, 11, 6, 7, 12, 0, 5, 14, 9}
    },
    {
        {10, 0, 9, 14, 6, 3, 15, 5, 1, 13, 12, 7, 11, 4, 2, 8},
        {13, 7, 0, 9, 3, 4, 6, 10, 2, 8, 5, 14, 12, 11, 15, 1},
        {13, 6, 4, 9, 8, 15, 3, 0, 11, 1, 2, 12, 5, 10, 14, 7},
        {1, 10, 13, 0, 6, 9, 8, 7, 4, 15, 14, 3, 11, 5, 2, 12}
    },
    {
        {7, 13, 14, 3, 0, 6, 9, 10, 1, 2, 8, 5, 11, 12, 4, 15},
        {13, 8, 11, 5, 6, 15, 0, 3, 4, 7, 2, 12, 1, 10, 14, 9},
        {10, 6, 9, 0, 12, 11, 7, 13, 15, 1, 3, 14, 5, 2, 8, 4},
        {3, 15, 0, 6, 10, 1, 13, 8, 9, 4, 5, 11, 12, 7, 2, 14}
    },
    {
        {2, 12, 4, 1, 7, 10, 11, 6, 8, 5, 3, 15, 13, 0, 14, 9},
        {14, 11, 2, 12, 4, 7, 13, 1, 5, 0, 15, 10, 3, 9, 8, 6},
        {4, 2, 1, 11, 10, 13, 7, 8, 15, 9, 12, 5, 6, 3, 0, 14},
        {11, 8, 12, 7, 1, 14, 2, 13, 6, 15, 0, 9, 10, 4, 5, 3}
    },
    {
        {12, 1, 10, 15, 9, 2, 6, 8, 0, 13, 3, 4, 14, 7, 5, 11},
        {10, 15, 4, 2, 7, 12, 9, 5, 6, 1, 13, 14, 0, 11, 3, 8},
        {9, 14, 15, 5, 2, 8, 12, 3, 7, 0, 4, 10, 1, 13, 11, 6},
        {4, 3, 2, 12, 9, 5, 15, 10, 11, 14, 1, 7, 6, 0, 8, 13}
    },
    {
        {4, 11, 2, 14, 15, 0, 8, 13, 3, 12, 9, 7, 5, 10, 6, 1},
        {13, 0, 11, 7, 4, 9, 1, 10, 14, 3, 5, 12, 2, 15, 8, 6},
        {1, 4, 11, 13, 12, 3, 7, 14, 10, 15, 6, 8, 0, 5, 9, 2},
        {6, 11, 13, 8, 1, 4, 10, 7, 9, 5, 0, 15, 14, 2, 3, 12}
    },
    {
        {13, 2, 8, 4, 6, 15, 11, 1, 10, 9, 3, 14, 5, 0, 12, 7},
        {1, 15, 13, 8, 10, 3, 7, 4, 12, 5, 6, 11, 0, 14, 9, 2},
        {7, 11, 4, 1, 9, 12, 14, 2, 0, 6, 10, 13, 15, 3, 5, 8},
        {2, 1, 14, 7, 4, 10, 8, 13, 15, 12, 9, 0, 3, 5, 6, 11}
    }
};

static const uint8_t PC1[56] = {
    57, 49, 41, 33, 25, 17, 9,
    1, 58, 50, 42, 34, 26, 18,
    10, 2, 59, 51, 43, 35, 27,
    19, 11, 3, 60, 52, 44, 36,
    63, 55, 47, 39, 31, 23, 15,
    7, 62, 54, 46, 38, 30, 22,
    14, 6, 61, 53, 45, 37, 29,
    21, 13, 5, 28, 20, 12, 4
};

static const uint8_t PC2[48] = {
    14, 17, 11, 24, 1, 5,
    3, 28, 15, 6, 21, 10,
    23, 19, 12, 4, 26, 8,
    16, 7, 27, 20, 13, 2,
    41, 52, 31, 37, 47, 55,
    30, 40, 51, 45, 33, 48,
    44, 49, 39, 56, 34, 53,
    46, 42, 50, 36, 29, 32
};

static const uint8_t SHIFT[16] = {1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1};

uint64_t permute(uint64_t in, const uint8_t *table, int n_in, int n_out) {
    uint64_t out = 0;
    for(int i = 0; i < n_out; i++) {
        uint64_t bit = (in >> (n_in - table[i])) & 1;
        out = (out << 1) | bit;
    }
    return out;
}

uint32_t des_f(uint32_t R, uint64_t K) {
    uint64_t x = permute(R, E, 32, 48) ^ K;
    uint32_t s = 0;
    for(int i = 0; i < 8; i++) {
        int b = (x >> (48 - ((6 * i) + 6)) & 0x3F);
        int row = ((b >> 4) & 2) | (b & 1);
        int column = (b >> 1) & 0xF;
        s = (s << 4) | S[i][row][column];
    }
    return (uint32_t)permute(s, P, 32, 32);
}

void des_key_schedule(uint64_t key, uint64_t K[16]) {
    uint64_t cd = permute(key, PC1, 64, 56);
    uint32_t C = (uint32_t)(cd >> 28);
    uint32_t D = (uint32_t)(cd & 0x0FFFFFFF);
    for(int i = 0; i < 16; i++) {
        for(int j = 0; j < SHIFT[i]; j++) {
            C = ((C << 1) | (C >> 27)) & 0x0FFFFFFF;
            D = ((D << 1) | (D >> 27)) & 0x0FFFFFFF;
        }
        K[i] = permute((uint64_t)C << 28 | D, PC2, 56, 48);
    }
}

uint64_t des_block(uint64_t in, const uint64_t K[16], int decrypt, FILE *f) {
    fprintf(f, "  %s: %016llX\n", decrypt ? "Giai ma" : "Ma hoa", (unsigned long long)in);

    uint64_t x = permute(in, IP, 64, 64);
    fprintf(f, "  Sau IP: %016llX\n", (unsigned long long)x);

    uint32_t L = (uint32_t)(x >> 32);
    uint32_t R = (uint32_t)x;

    fprintf(f, "  Vong    Left      Right     Round Key\n");
    for(int i = 0; i < 16; i++) {
        uint64_t k = decrypt ? K[15 - i] : K[i];
        uint32_t newR = L ^ des_f(R, k);
        if(i < 15) {
            L = R;
            R = newR;
        }
        else {
            L = newR;
        }
        fprintf(f, "  %2d      %08X  %08X  %012llX\n", i + 1, L, R, (unsigned long long)k);
    }

    uint64_t out = permute(((uint64_t)L << 32) | R, FP, 64, 64);
    fprintf(f, "  Ket qua: %016llX\n\n", (unsigned long long)out);
    return out;
}

uint64_t bytes_to_block(const uint8_t *b) {
    uint64_t x = 0;
    for(int i = 0; i < 8; i++) {
        x = (x << 8) | b[i];
    }
    return x;
}

void block_to_bytes(uint64_t x, uint8_t *b) {
    for(int i = 7; i >= 0; i--) {
        b[i] = (uint8_t)(x & 0xFF);
        x >>= 8;
    }
}

void print_hex(const char *label, const uint8_t *b, size_t len) {
    printf("%s", label);
    for(size_t i = 0; i < len; i++) {
        printf("%02X", b[i]);
    }
    printf("\n");
}

size_t des_cbc_encrypt(const uint8_t *pt, size_t len, const uint64_t K[16], uint64_t iv, uint8_t *ct, FILE *f) {
    uint8_t buf[MAX_TEXT + 16];
    size_t pad = 8 - (len % 8);
    size_t total = len + pad;
    memcpy(buf, pt, len);
    for(size_t i = len; i < total; i++) {
        buf[i] = (uint8_t)pad;
    }
    uint64_t previous = iv;
    for(size_t i = 0; i < (total / 8); i++) {
        uint64_t p = bytes_to_block(buf + (8 * i));
        fprintf(f, "[CBC ma hoa] Khoi %zu: P = %016llX, P xor C_previous = %016llX\n", i, (unsigned long long)p, (unsigned long long)(p ^ previous));
        uint64_t c = des_block(p ^ previous, K, 0, f);
        block_to_bytes(c, ct + (8 * i));
        previous = c;
    }
    return total;
}

size_t des_cbc_decrypt(const uint8_t *ct, size_t len, const uint64_t K[16], uint64_t iv, uint8_t *pt, FILE *f) {
    uint64_t previous = iv;
    for(size_t i = 0; i < (len / 8); i++) {
        uint64_t c = bytes_to_block(ct + (8 * i));
        fprintf(f, "[CBC giai ma] Khoi %zu: C = %016llX\n", i, (unsigned long long)c);
        uint64_t p = des_block(c, K, 1, f) ^ previous;
        block_to_bytes(p, pt + (8 * i));
        previous = c;
    }

    size_t pad = pt[len - 1];
    if(pad < 1 || pad > 8) {
        fprintf(f, "Loi: byte dem khong hop le (%zu)\n", pad);
        return len;
    }
    return len - pad;
}

void des_ctr_encrypt(const uint8_t *pt, size_t len, const uint64_t K[16], uint32_t nonce, uint8_t *ct, FILE *f) {
    for(size_t i = 0; (i * 8) < len; i++) {
        uint64_t ctr = ((uint64_t)nonce << 32) | (uint32_t)i;
        fprintf(f, "[CTR ma hoa] Khoi %zu: bo dem = %016llX\n", i, (unsigned long long)ctr);
        uint8_t ks[8];
        block_to_bytes(des_block(ctr, K, 0, f), ks);
        for(size_t j = 0; j < 8 && ((8 * i) + j) < len; j++) {
            ct[(8 * i) + j] = pt[(8 * i) + j] ^ ks[j];
        }
    }
}

void des_ctr_decrypt(const uint8_t *ct, size_t len, const uint64_t K[16], uint32_t nonce, uint8_t *pt, FILE *f) {
    for(size_t i = 0; (8 * i) < len; i++) {
        uint64_t ctr = ((uint64_t)nonce << 32) | (uint32_t)i;
        fprintf(f, "[CTR giai ma] Khoi %zu: bo dem = %016llX\n", i, (unsigned long long)ctr);
        uint8_t ks[8];
        block_to_bytes(des_block(ctr, K, 0, f), ks);
        for(size_t j = 0; j < 8 && ((8 * i) + j) < len; j++) {
            pt[(8 * i) + j] = ct[(8 * i) + j] ^ ks[j];
        }
    }
}

int main(void) {
    FILE *f = fopen("des_output.txt", "w");
    if(f == NULL) {
        printf("Khong mo duoc file des_output.txt\n");
        return 1;
    }

    uint64_t K[16];

    uint64_t tv_plain = 0x0000000000000011ULL;
    uint64_t tv_key = 0x0000000000000000ULL;
    des_key_schedule(tv_key, K);
    fprintf(f, "PHAN 1: TEST VECTOR\n");
    fprintf(f, "Plaintext: %016llX\nKey: %016llX\n\n", (unsigned long long)tv_plain, (unsigned long long)tv_key);
    uint64_t tv_c = des_block(tv_plain, K, 0, f);
    uint64_t tv_p = des_block(tv_c, K, 1, f);
    printf("[Test vector] P = %016llX, K = %016llX\n", (unsigned long long)tv_plain, (unsigned long long)tv_key);
    printf("              C = %016llX, giai ma lai = %016llX\n\n", (unsigned long long)tv_c, (unsigned long long)tv_p);

    uint64_t key = 0x133457799BBCDFF1ULL;
    uint64_t iv = 0x0011223344556677ULL;
    uint32_t nonce = 0xA1B2C3D4;
    des_key_schedule(key, K);

    char text[MAX_TEXT];
    printf("Nhap chuoi: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';
    size_t len = strlen(text);

    fprintf(f, "PHAN 2: CHUOI NHAP\n");
    fprintf(f, "Chuoi: %s\nDo dai: %zu byte\n", text, len);
    fprintf(f, "Key: %016llX\nIV: %016llX\nNonce: %08X\n\n", (unsigned long long)key, (unsigned long long)iv, nonce);

    uint8_t ct[MAX_TEXT + 16], pt[MAX_TEXT + 16];

    fprintf(f, "CBC\n");
    size_t clen = des_cbc_encrypt((const uint8_t *)text, len, K, iv, ct, f);
    print_hex("CBC ciphertext: ", ct, clen);
    size_t plen = des_cbc_decrypt(ct, clen, K, iv, pt, f);
    print_hex("CBC giai ma (hex): ", pt, plen);
    pt[plen] = '\0';
    printf("CBC giai ma: %s\n", (char *)pt);

    fprintf(f, "CTR\n");
    des_ctr_encrypt((const uint8_t *)text, len, K, nonce, ct, f);
    print_hex("CTR ciphertext: ", ct, len);
    des_ctr_decrypt(ct, len, K, nonce, pt, f);
    pt[len] = '\0';
    printf("CTR giai ma: %s\n", (char *)pt);

    fclose(f);
    return 0;
}