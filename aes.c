#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define MAX_TEXT 512

static const uint8_t SBOX[256] = {
    0x63, 0x7C, 0x77, 0x7B, 0xF2, 0x6B, 0x6F, 0xC5, 0x30, 0x01, 0x67, 0x2B, 0xFE, 0xD7, 0xAB, 0x76,
    0xCA, 0x82, 0xC9, 0x7D, 0xFA, 0x59, 0x47, 0xF0, 0xAD, 0xD4, 0xA2, 0xAF, 0x9C, 0xA4, 0x72, 0xC0,
    0xB7, 0xFD, 0x93, 0x26, 0x36, 0x3F, 0xF7, 0xCC, 0x34, 0xA5, 0xE5, 0xF1, 0x71, 0xD8, 0x31, 0x15,
    0x04, 0xC7, 0x23, 0xC3, 0x18, 0x96, 0x05, 0x9A, 0x07, 0x12, 0x80, 0xE2, 0xEB, 0x27, 0xB2, 0x75,
    0x09, 0x83, 0x2C, 0x1A, 0x1B, 0x6E, 0x5A, 0xA0, 0x52, 0x3B, 0xD6, 0xB3, 0x29, 0xE3, 0x2F, 0x84,
    0x53, 0xD1, 0x00, 0xED, 0x20, 0xFC, 0xB1, 0x5B, 0x6A, 0xCB, 0xBE, 0x39, 0x4A, 0x4C, 0x58, 0xCF,
    0xD0, 0xEF, 0xAA, 0xFB, 0x43, 0x4D, 0x33, 0x85, 0x45, 0xF9, 0x02, 0x7F, 0x50, 0x3C, 0x9F, 0xA8,
    0x51, 0xA3, 0x40, 0x8F, 0x92, 0x9D, 0x38, 0xF5, 0xBC, 0xB6, 0xDA, 0x21, 0x10, 0xFF, 0xF3, 0xD2,
    0xCD, 0x0C, 0x13, 0xEC, 0x5F, 0x97, 0x44, 0x17, 0xC4, 0xA7, 0x7E, 0x3D, 0x64, 0x5D, 0x19, 0x73,
    0x60, 0x81, 0x4F, 0xDC, 0x22, 0x2A, 0x90, 0x88, 0x46, 0xEE, 0xB8, 0x14, 0xDE, 0x5E, 0x0B, 0xDB,
    0xE0, 0x32, 0x3A, 0x0A, 0x49, 0x06, 0x24, 0x5C, 0xC2, 0xD3, 0xAC, 0x62, 0x91, 0x95, 0xE4, 0x79,
    0xE7, 0xC8, 0x37, 0x6D, 0x8D, 0xD5, 0x4E, 0xA9, 0x6C, 0x56, 0xF4, 0xEA, 0x65, 0x7A, 0xAE, 0x08,
    0xBA, 0x78, 0x25, 0x2E, 0x1C, 0xA6, 0xB4, 0xC6, 0xE8, 0xDD, 0x74, 0x1F, 0x4B, 0xBD, 0x8B, 0x8A,
    0x70, 0x3E, 0xB5, 0x66, 0x48, 0x03, 0xF6, 0x0E, 0x61, 0x35, 0x57, 0xB9, 0x86, 0xC1, 0x1D, 0x9E,
    0xE1, 0xF8, 0x98, 0x11, 0x69, 0xD9, 0x8E, 0x94, 0x9B, 0x1E, 0x87, 0xE9, 0xCE, 0x55, 0x28, 0xDF,
    0x8C, 0xA1, 0x89, 0x0D, 0xBF, 0xE6, 0x42, 0x68, 0x41, 0x99, 0x2D, 0x0F, 0xB0, 0x54, 0xBB, 0x16
};

static const uint8_t INV_SBOX[256] = {
    0x52, 0x09, 0x6A, 0xD5, 0x30, 0x36, 0xA5, 0x38, 0xBF, 0x40, 0xA3, 0x9E, 0x81, 0xF3, 0xD7, 0xFB,
    0x7C, 0xE3, 0x39, 0x82, 0x9B, 0x2F, 0xFF, 0x87, 0x34, 0x8E, 0x43, 0x44, 0xC4, 0xDE, 0xE9, 0xCB,
    0x54, 0x7B, 0x94, 0x32, 0xA6, 0xC2, 0x23, 0x3D, 0xEE, 0x4C, 0x95, 0x0B, 0x42, 0xFA, 0xC3, 0x4E,
    0x08, 0x2E, 0xA1, 0x66, 0x28, 0xD9, 0x24, 0xB2, 0x76, 0x5B, 0xA2, 0x49, 0x6D, 0x8B, 0xD1, 0x25,
    0x72, 0xF8, 0xF6, 0x64, 0x86, 0x68, 0x98, 0x16, 0xD4, 0xA4, 0x5C, 0xCC, 0x5D, 0x65, 0xB6, 0x92,
    0x6C, 0x70, 0x48, 0x50, 0xFD, 0xED, 0xB9, 0xDA, 0x5E, 0x15, 0x46, 0x57, 0xA7, 0x8D, 0x9D, 0x84,
    0x90, 0xD8, 0xAB, 0x00, 0x8C, 0xBC, 0xD3, 0x0A, 0xF7, 0xE4, 0x58, 0x05, 0xB8, 0xB3, 0x45, 0x06,
    0xD0, 0x2C, 0x1E, 0x8F, 0xCA, 0x3F, 0x0F, 0x02, 0xC1, 0xAF, 0xBD, 0x03, 0x01, 0x13, 0x8A, 0x6B,
    0x3A, 0x91, 0x11, 0x41, 0x4F, 0x67, 0xDC, 0xEA, 0x97, 0xF2, 0xCF, 0xCE, 0xF0, 0xB4, 0xE6, 0x73,
    0x96, 0xAC, 0x74, 0x22, 0xE7, 0xAD, 0x35, 0x85, 0xE2, 0xF9, 0x37, 0xE8, 0x1C, 0x75, 0xDF, 0x6E,
    0x47, 0xF1, 0x1A, 0x71, 0x1D, 0x29, 0xC5, 0x89, 0x6F, 0xB7, 0x62, 0x0E, 0xAA, 0x18, 0xBE, 0x1B,
    0xFC, 0x56, 0x3E, 0x4B, 0xC6, 0xD2, 0x79, 0x20, 0x9A, 0xDB, 0xC0, 0xFE, 0x78, 0xCD, 0x5A, 0xF4,
    0x1F, 0xDD, 0xA8, 0x33, 0x88, 0x07, 0xC7, 0x31, 0xB1, 0x12, 0x10, 0x59, 0x27, 0x80, 0xEC, 0x5F,
    0x60, 0x51, 0x7F, 0xA9, 0x19, 0xB5, 0x4A, 0x0D, 0x2D, 0xE5, 0x7A, 0x9F, 0x93, 0xC9, 0x9C, 0xEF,
    0xA0, 0xE0, 0x3B, 0x4D, 0xAE, 0x2A, 0xF5, 0xB0, 0xC8, 0xEB, 0xBB, 0x3C, 0x83, 0x53, 0x99, 0x61,
    0x17, 0x2B, 0x04, 0x7E, 0xBA, 0x77, 0xD6, 0x26, 0xE1, 0x69, 0x14, 0x63, 0x55, 0x21, 0x0C, 0x7D
};

static const uint8_t RCON[11] = {0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1B, 0x36};

void sub_bytes(uint8_t s[4][4]) {
    for(int r = 0; r < 4; r++) {
        for(int c = 0; c < 4; c++) {
            s[r][c] = SBOX[s[r][c]];
        }
    }
}

void inv_sub_bytes(uint8_t s[4][4]) {
    for(int r = 0; r < 4; r++) {
        for(int c = 0; c < 4; c++) {
            s[r][c] = INV_SBOX[s[r][c]];
        }
    }
}

void shift_rows(uint8_t s[4][4]) {
    for(int r = 1; r < 4; r++) {
        uint8_t t[4];
        for(int c = 0; c < 4; c++) {
            t[c] = s[r][(c + r) % 4];
        }
        for(int c = 0; c < 4; c++) {
            s[r][c] = t[c];
        }
    }
}

void inv_shift_rows(uint8_t s[4][4]) {
    for(int r = 1; r < 4; r++) {
        uint8_t t[4];
        for(int c = 0; c < 4; c++) {
            t[c] = s[r][(c - r + 4) % 4];
        }
        for(int c = 0; c < 4; c++) {
            s[r][c] = t[c];
        }
    }
}

uint8_t xtime(uint8_t a) {
    return (uint8_t)((a << 1) ^ ((a & 0x80) ? 0x1B : 0x00));
}

uint8_t gf_mul(uint8_t a, uint8_t b) {
    uint8_t r = 0;
    for(int i = 0; i < 8; i++) {
        if((b >> i) & 1) {
            r ^= a;
        }
        a = xtime(a);
    }
    return r;
}

void mix_columns(uint8_t s[4][4]) {
    for(int c = 0; c < 4; c++) {
        uint8_t a0 = s[0][c], a1 = s[1][c], a2 = s[2][c], a3 = s[3][c];

        s[0][c] = xtime(a0) ^ (xtime(a1) ^ a1) ^ a2 ^ a3;
        s[1][c] = a0 ^ xtime(a1) ^ (xtime(a2) ^ a2) ^ a3;
        s[2][c] = a0 ^ a1 ^ xtime(a2) ^ (xtime(a3) ^ a3);
        s[3][c] = (xtime(a0) ^ a0) ^ a1 ^ a2 ^ xtime(a3);
    }
}

void inv_mix_columns(uint8_t s[4][4]) {
    for(int c = 0; c < 4; c++) {
        uint8_t a0 = s[0][c], a1 = s[1][c], a2 = s[2][c], a3 = s[3][c];

        s[0][c] = gf_mul(a0, 0x0E) ^ gf_mul(a1, 0x0B) ^ gf_mul(a2, 0x0D) ^ gf_mul(a3, 0x09);
        s[1][c] = gf_mul(a0, 0x09) ^ gf_mul(a1, 0x0E) ^ gf_mul(a2, 0x0B) ^ gf_mul(a3, 0x0D);
        s[2][c] = gf_mul(a0, 0x0D) ^ gf_mul(a1, 0x09) ^ gf_mul(a2, 0x0E) ^ gf_mul(a3, 0x0B);
        s[3][c] = gf_mul(a0, 0x0B) ^ gf_mul(a1, 0x0D) ^ gf_mul(a2, 0x09) ^ gf_mul(a3, 0x0E);
    }
}

void add_round_key(uint8_t s[4][4], uint8_t w[44][4], int round) {
    for(int c = 0; c < 4; c++) {
        for(int r = 0; r < 4; r++) {
            s[r][c] ^= w[4 * round + c][r];
        }
    }
}

void aes_key_expansion(const uint8_t key[16], uint8_t w[44][4]) {
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            w[i][j] = key[4 * i + j];
        }
    }
    for(int i = 4; i < 44; i++) {
        uint8_t t[4];
        for(int j = 0; j < 4; j++) {
            t[j] = w[i - 1][j];
        }
        if(i % 4 == 0) {
            uint8_t temp = t[0];
            t[0] = t[1];
            t[1] = t[2];
            t[2] = t[3];
            t[3] = temp;

            for(int j = 0; j < 4; j ++) {
                t[j] = SBOX[t[j]];
            }
            t[0] ^= RCON[i / 4];
        }
        for(int j = 0; j < 4; j++) {
            w[i][j] = t[j] ^ w[i - 4][j];
        }
    }
}

void print_state_file(FILE *f, const char *label, uint8_t s[4][4]) {
    fprintf(f, "  %s\n", label);
    for(int r = 0; r < 4; r++) {
        fprintf(f, "      %02X %02X %02X %02X\n", s[r][0], s[r][1], s[r][2], s[r][3]);
    }
}

void print_round(FILE *f, int round, const char *h1, uint8_t a[4][4], const char *h2, uint8_t b[4][4], const char *h3, uint8_t c[4][4], const char *h4, uint8_t d[4][4]) {
    fprintf(f, "  Vong %d\n", round);
    fprintf(f, "      %-15s%-15s%-15s%-15s\n", h1, h2, h3, h4);
    for(int r = 0; r < 4; r++) {
        fprintf(f, "      %02X %02X %02X %02X    %02X %02X %02X %02X    %02X %02X %02X %02X    %02X %02X %02X %02X\n", a[r][0], a[r][1], a[r][2], a[r][3], b[r][0], b[r][1], b[r][2], b[r][3], c[r][0], c[r][1], c[r][2], c[r][3], d[r][0], d[r][1], d[r][2], d[r][3]);
    }
}

void aes_encrypt_block(const uint8_t in[16], uint8_t out[16], uint8_t w[44][4], FILE *f) {
    uint8_t s[4][4], sb[4][4], sr[4][4], mc[4][4];

    for(int r = 0; r < 4; r++) {
        for(int c = 0; c < 4; c++) {
            s[r][c] = in[r + 4 * c];
        }
    }
    print_state_file(f, "Ma hoa - input state", s);

    add_round_key(s, w, 0);
    print_state_file(f, "Vong 0 (pre-round)", s);

    for(int round = 1; round <= 10; round++) {
        sub_bytes(s);
        memcpy(sb, s, 16);
        shift_rows(s);
        memcpy(sr, s, 16);
        if(round < 10) {
            mix_columns(s);
        }
        memcpy(mc, s, 16);
        add_round_key(s, w, round);
        print_round(f, round, "SubBytes", sb, "ShiftRows", sr, "MixColumns", mc, "AddRoundKey", s);
    }

    for(int c = 0; c < 4; c++) {
        for(int r = 0; r < 4; r++) {
            out[r + 4 * c] = s[r][c];
        }
    }
    fprintf(f, "\n");
}

void aes_decrypt_block(const uint8_t in[16], uint8_t out[16], uint8_t w[44][4], FILE *f) {
    uint8_t s[4][4], ak[4][4], mc[4][4], sr[4][4];

    for(int r = 0; r < 4; r++) {
        for(int c = 0; c < 4; c++) {
            s[r][c] = in[r + 4 * c];
        }
    }
    print_state_file(f, "Giai ma - input state", s);

    for(int round = 10; round >= 1; round--) {
        add_round_key(s, w, round);
        memcpy(ak, s, 16);
        if(round < 10) {
            inv_mix_columns(s);
        }
        memcpy(mc, s, 16);
        inv_shift_rows(s);
        memcpy(sr, s, 16);
        inv_sub_bytes(s);
        print_round(f, round, "AddRoundKey", ak, "InvMixColumns", mc, "InvShiftRows", sr, "InvSubBytes", s);
    }

    add_round_key(s, w, 0);
    print_state_file(f, "Go vong 0 (AddRoundKey K0)", s);

    for(int c = 0; c < 4; c++) {
        for(int r = 0; r < 4; r++) {
            out[r + 4 * c] = s[r][c];
        }
    }
    fprintf(f, "\n");
}

void print_hex(const char * label, const uint8_t *b, size_t len) {
    printf("%s", label);
    for(size_t i = 0; i < len; i++) {
        printf("%02X", b[i]);
    }
    printf("\n");
}

size_t aes_cbc_encrypt(const uint8_t *pt, size_t len, uint8_t w[44][4], const uint8_t iv[16], uint8_t *ct, FILE *f) {
    uint8_t buf[MAX_TEXT + 16];
    size_t pad = 16 - (len % 16);
    size_t total = len + pad;
    memcpy(buf, pt, len);
    for(size_t i = len; i < total; i++) {
        buf[i] = (uint8_t)pad;
    }

    uint8_t previous[16];
    memcpy(previous, iv, 16);
    for(size_t i = 0; i < (total / 16); i++) {
        uint8_t x[16];
        for(int j = 0; j < 16; j++) {
            x[j] = buf[16 * i + j] ^ previous[j];
        }
        fprintf(f, "[CBC ma hoa] Khoi %zu\n", i);
        aes_encrypt_block(x, ct + (16 * i), w, f);
        memcpy(previous, ct + (16 * i), 16);
    }
    return total;
}

size_t aes_cbc_decrypt(const uint8_t *ct, size_t len, uint8_t w[44][4], const uint8_t iv[16], uint8_t *pt, FILE *f) {
    uint8_t previous[16];
    memcpy(previous, iv, 16);
    for(size_t i = 0; i < (len / 16); i++) {
        uint8_t x[16];
        fprintf(f, "[CBC giai ma] Khoi %zu\n", i);
        aes_decrypt_block(ct + (16 * i), x, w, f);
        for(int j = 0; j < 16; j++) {
            pt[(16 * i) + j] = x[j] ^ previous[j];
        }
        memcpy(previous, pt + (16 * i), 16);
    }

    size_t pad = pt[len - 1];
    if(pad < 1 || pad > 16) {
        fprintf(f, "Loi: byte dem khong hop le (%zu)\n", pad);
        return len;
    }
    return len - pad;
}

void counter(const uint8_t nonce[16], uint64_t i, uint8_t ctr[16]) {
    for(int j = 0; j < 8; j++) {
        ctr[j] = nonce[j];
    }
    for(int j = 15; j >= 8; j--) {
        ctr[j] = (uint8_t)(i & 0xFF);
        i >>= 8;
    }
}

void aes_ctr_encrypt(const uint8_t *pt, size_t len, uint8_t w[44][4], const uint8_t nonce[8], uint8_t *ct, FILE *f) {
    for(size_t i = 0; (16 * i) < len; i++) {
        uint8_t ctr[16], ks[16];
        counter(nonce, i, ctr);
        fprintf(f, "[CTR ma hoa] Khoi %zu\n", i);
        aes_encrypt_block(ctr, ks, w, f);
        for(size_t j = 0; j < 16 && (16 * i) + j < len; j++) {
            ct[(16 * i) + j] = pt[(16 * i) + j] ^ ks[j];
        }
    }
}

void aes_ctr_decrypt(const uint8_t *ct, size_t len, uint8_t w[44][4], const uint8_t nonce[8], uint8_t *pt, FILE *f) {
    for(size_t i = 0; (16 * i) < len; i++) {
        uint8_t ctr[16], ks[16];
        counter(nonce, i, ctr);
        fprintf(f, "[CTR giai ma] Khoi %zu\n", i);
        aes_encrypt_block(ctr, ks, w, f);
        for(size_t j = 0; j < 16 && (16 * i) + j < len; j++) {
            pt[(16 * i) + j] = ct[(16 * i) + j] ^ ks[j];
        }
    }
}

int main(void) {
    FILE *f = fopen("aes_output.txt", "w");
    if(f == NULL) {
        printf("Khong mo duoc file aes_output.txt\n");
        return 1;
    }
    uint8_t w[44][4];

    uint8_t tv_plain[16] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11};
    uint8_t tv_key[16] = {0};
    uint8_t tv_c[16], tv_p[16];
    aes_key_expansion(tv_key, w);
    fprintf(f, "PHAN 1: TEST VECTOR\n");
    aes_encrypt_block(tv_plain, tv_c, w, f);
    aes_decrypt_block(tv_c, tv_p, w, f);
    print_hex("[Test vector] P = ", tv_plain, 16);
    print_hex("              K = ", tv_key, 16);
    print_hex("              C = ", tv_c, 16);
    print_hex("              giai ma lai = ", tv_p, 16);
    printf("\n");

    uint8_t key[16]  = {0x24, 0x75, 0xA2, 0xB3, 0x34, 0x75, 0x56, 0x88, 0x31, 0xE2, 0x12, 0x00, 0x13, 0xAA, 0x54, 0x87};
    uint8_t iv[16]   = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};   /* thuc te IV phai ngau nhien - slide 31 */
    uint8_t nonce[8] = {0xA1, 0xB2, 0xC3, 0xD4, 0xE5, 0xF6, 0x07, 0x18};
    aes_key_expansion(key, w);

    char text[MAX_TEXT];
    printf("Nhap chuoi: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';
    size_t len = strlen(text);

    fprintf(f, "PHAN 2: CHUOI NHAP\n");
    fprintf(f, "Chuoi: %s\nDo dai: %zu byte\n", text, len);
    fprintf(f, "Key: ");
    for(int i = 0; i < 16; i++) {
        fprintf(f, "%02X", key[i]);
    }
    fprintf(f, "\nIV: ");
    for(int i = 0; i < 16; i++) {
        fprintf(f, "%02X", iv[i]);
    }
    fprintf(f, "\nNonce: ");
    for(int i = 0; i < 16; i++) {
        fprintf(f, "%02X", nonce[i]);
    }

    uint8_t ct[MAX_TEXT + 16], pt[MAX_TEXT + 16];

    fprintf(f, "CBC\n");
    size_t clen = aes_cbc_encrypt((const uint8_t *)text, len, w, iv, ct, f);
    print_hex("CBC ciphertext: ", ct, clen);
    size_t plen = aes_cbc_decrypt(ct, clen, w, iv, pt, f);
    print_hex("CBC giai ma (hex): ", pt, plen);
    pt[plen] = '\0';
    printf("CBC giai ma: %s\n", (char *)pt);

    fprintf(f, "CTR\n");
    aes_ctr_encrypt((const uint8_t *)text, len, w, nonce, ct, f);
    print_hex("CTR ciphertext: ", ct, len);
    aes_ctr_decrypt(ct, len, w, nonce, pt, f);
    pt[len] = '\0';
    printf("CTR giai ma: %s\n", (char *)pt);

    fclose(f);
    return 0;
}