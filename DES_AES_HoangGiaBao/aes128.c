#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define AES_BLOCK_SIZE  16
#define SO_TU_KHOI_NB   4
#define SO_TU_KHOA_NK   4
#define SO_VONG_NR      10

/* =========================================================================
 * PHẦN 1: CÁC BẢNG HẰNG SỐ CHUẨN FIPS 197 CỦA THUẬT TOÁN AES-128
 * ========================================================================= */

static const uint8_t HOP_S[256] = {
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

static const uint8_t HOP_S_NGUOC[256] = {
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

static const uint8_t HANG_SO_RCON[11] = {
    0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1B, 0x36
};

/* =========================================================================
 * PHẦN 2: CÁC HÀM TOÁN HỌC TRƯỜNG GF(2^8), HIỂN THỊ & CHUYỂN ĐỔI KHỐI 16 BYTE
 * ========================================================================= */

uint8_t nhan_xtime(uint8_t x) {
    uint8_t ket_qua = (uint8_t)(x << 1);
    if (x & 0x80) {
        ket_qua ^= 0x1B;
    }
    return ket_qua;
}

uint8_t nhan_gf28(uint8_t a, uint8_t b) {
    uint8_t ket_qua = 0;
    uint8_t p = a;
    for (int bit = 0; bit < 8; bit++) {
        if (b & 1) {
            ket_qua ^= p;
        }
        p = nhan_xtime(p);
        b >>= 1;
    }
    return ket_qua;
}

void ghep_16byte_thanh_ma_tran(const uint8_t buf[16], uint8_t state[4][4]) {
    for (int i = 0; i < 16; i++) {
        state[i % 4][i / 4] = buf[i];
    }
}

void tach_ma_tran_thanh_16byte(const uint8_t state[4][4], uint8_t buf[16]) {
    for (int cot = 0; cot < 4; cot++) {
        for (int hang = 0; hang < 4; hang++) {
            buf[cot * 4 + hang] = state[hang][cot];
        }
    }
}

void in_chuoi_16byte_hex(const uint8_t du_lieu[16]) {
    for (int i = 0; i < 16; i++) {
        printf("%02X%s", du_lieu[i], (i % 2 == 1 && i < 15) ? " " : "");
    }
}

void in_mang_byte_hex(const uint8_t *du_lieu, size_t do_dai) {
    for (size_t i = 0; i < do_dai; i++) {
        printf("%02X ", du_lieu[i]);
    }
}

void in_trang_thai_hex(const char *nhan, const uint8_t state[4][4]) {
    uint8_t tam[16];
    tach_ma_tran_thanh_16byte(state, tam);
    printf("      + %-22s: ", nhan);
    in_chuoi_16byte_hex(tam);
    printf("\n");
}

void in_ma_tran_4x4(const uint8_t state[4][4]) {
    for (int hang = 0; hang < 4; hang++) {
        printf("        [ ");
        for (int cot = 0; cot < 4; cot++) {
            printf("%02X ", state[hang][cot]);
        }
        printf("]\n");
    }
}

/* =========================================================================
 * PHẦN 3: LẬP LỊCH KHÓA (KEY EXPANSION: 16 BYTE -> 11 KHÓA VÒNG)
 * ========================================================================= */

void mo_rong_khoa(const uint8_t khoa_goc[16], uint8_t khoa_vong[11][16], int in_chi_tiet) {
    uint8_t w[44][4];

    for (int i = 0; i < SO_TU_KHOA_NK; i++) {
        w[i][0] = khoa_goc[4 * i];
        w[i][1] = khoa_goc[4 * i + 1];
        w[i][2] = khoa_goc[4 * i + 2];
        w[i][3] = khoa_goc[4 * i + 3];
    }

    for (int i = SO_TU_KHOA_NK; i < SO_TU_KHOI_NB * (SO_VONG_NR + 1); i++) {
        uint8_t tam[4] = { w[i - 1][0], w[i - 1][1], w[i - 1][2], w[i - 1][3] };

        if (i % SO_TU_KHOA_NK == 0) {
            uint8_t byte_dau = tam[0];
            tam[0] = tam[1];
            tam[1] = tam[2];
            tam[2] = tam[3];
            tam[3] = byte_dau;

            for (int k = 0; k < 4; k++) {
                tam[k] = HOP_S[tam[k]];
            }
            tam[0] ^= HANG_SO_RCON[i / SO_TU_KHOA_NK];
        }

        for (int k = 0; k < 4; k++) {
            w[i][k] = w[i - SO_TU_KHOA_NK][k] ^ tam[k];
        }
    }

    for (int vong = 0; vong <= SO_VONG_NR; vong++) {
        for (int tu = 0; tu < 4; tu++) {
            for (int b = 0; b < 4; b++) {
                khoa_vong[vong][tu * 4 + b] = w[vong * 4 + tu][b];
            }
        }
    }

    if (in_chi_tiet) {
        printf("\n  --- [MO RONG KHOA AES-128 - KEY EXPANSION] ---\n");
        for (int vong = 0; vong <= SO_VONG_NR; vong++) {
            printf("    Khoa vong k_%-2d : ", vong);
            in_chuoi_16byte_hex(khoa_vong[vong]);
            printf("\n");
        }
    }
}

/* =========================================================================
 * PHẦN 4: MÃ HÓA & GIẢI MÃ 1 KHỐI LÕI 128-BIT AES-128
 * ========================================================================= */

void add_round_key(uint8_t state[4][4], const uint8_t k_vong[16]) {
    for (int cot = 0; cot < 4; cot++) {
        for (int hang = 0; hang < 4; hang++) {
            state[hang][cot] ^= k_vong[cot * 4 + hang];
        }
    }
}

void sub_bytes(uint8_t state[4][4]) {
    for (int hang = 0; hang < 4; hang++) {
        for (int cot = 0; cot < 4; cot++) {
            state[hang][cot] = HOP_S[state[hang][cot]];
        }
    }
}

void shift_rows(uint8_t state[4][4]) {
    uint8_t tam;
    tam = state[1][0]; state[1][0] = state[1][1]; state[1][1] = state[1][2]; state[1][2] = state[1][3]; state[1][3] = tam;
    tam = state[2][0]; state[2][0] = state[2][2]; state[2][2] = tam;
    tam = state[2][1]; state[2][1] = state[2][3]; state[2][3] = tam;
    tam = state[3][3]; state[3][3] = state[3][2]; state[3][2] = state[3][1]; state[3][1] = state[3][0]; state[3][0] = tam;
}

void mix_columns(uint8_t state[4][4]) {
    for (int cot = 0; cot < 4; cot++) {
        uint8_t a0 = state[0][cot], a1 = state[1][cot], a2 = state[2][cot], a3 = state[3][cot];
        state[0][cot] = nhan_gf28(0x02, a0) ^ nhan_gf28(0x03, a1) ^ a2 ^ a3;
        state[1][cot] = a0 ^ nhan_gf28(0x02, a1) ^ nhan_gf28(0x03, a2) ^ a3;
        state[2][cot] = a0 ^ a1 ^ nhan_gf28(0x02, a2) ^ nhan_gf28(0x03, a3);
        state[3][cot] = nhan_gf28(0x03, a0) ^ a1 ^ a2 ^ nhan_gf28(0x02, a3);
    }
}

void inv_sub_bytes(uint8_t state[4][4]) {
    for (int hang = 0; hang < 4; hang++) {
        for (int cot = 0; cot < 4; cot++) {
            state[hang][cot] = HOP_S_NGUOC[state[hang][cot]];
        }
    }
}

void inv_shift_rows(uint8_t state[4][4]) {
    uint8_t tam;
    tam = state[1][3]; state[1][3] = state[1][2]; state[1][2] = state[1][1]; state[1][1] = state[1][0]; state[1][0] = tam;
    tam = state[2][0]; state[2][0] = state[2][2]; state[2][2] = tam;
    tam = state[2][1]; state[2][1] = state[2][3]; state[2][3] = tam;
    tam = state[3][0]; state[3][0] = state[3][1]; state[3][1] = state[3][2]; state[3][2] = state[3][3]; state[3][3] = tam;
}

void inv_mix_columns(uint8_t state[4][4]) {
    for (int cot = 0; cot < 4; cot++) {
        uint8_t a0 = state[0][cot], a1 = state[1][cot], a2 = state[2][cot], a3 = state[3][cot];
        state[0][cot] = nhan_gf28(0x0E, a0) ^ nhan_gf28(0x0B, a1) ^ nhan_gf28(0x0D, a2) ^ nhan_gf28(0x09, a3);
        state[1][cot] = nhan_gf28(0x09, a0) ^ nhan_gf28(0x0E, a1) ^ nhan_gf28(0x0B, a2) ^ nhan_gf28(0x0D, a3);
        state[2][cot] = nhan_gf28(0x0D, a0) ^ nhan_gf28(0x09, a1) ^ nhan_gf28(0x0E, a2) ^ nhan_gf28(0x0B, a3);
        state[3][cot] = nhan_gf28(0x0B, a0) ^ nhan_gf28(0x0D, a1) ^ nhan_gf28(0x09, a2) ^ nhan_gf28(0x0E, a3);
    }
}

void ma_hoa_aes128(const uint8_t ban_ro[16], const uint8_t khoa[16],
                   uint8_t ban_ma[16], int in_chi_tiet) {
    uint8_t khoa_vong[11][16];
    mo_rong_khoa(khoa, khoa_vong, in_chi_tiet);

    uint8_t state[4][4];
    ghep_16byte_thanh_ma_tran(ban_ro, state);

    if (in_chi_tiet) {
        printf("\n  --- [MA HOA AES-128: KHOI TAO & 10 VONG BIEN DOI] ---\n");
        in_trang_thai_hex("Dau vao (128-bit)", state);
        printf("    Ma tran trang thai ban dau (nap theo cot):\n");
        in_ma_tran_4x4(state);
    }

    add_round_key(state, khoa_vong[0]);
    if (in_chi_tiet) {
        printf("    [Khoi tao] Cong khoa dau k_0:\n");
        in_trang_thai_hex("Dau vao ^ k_0", state);
    }

    for (int vong = 1; vong <= SO_VONG_NR - 1; vong++) {
        if (in_chi_tiet) printf("    [Vong %2d]\n", vong);

        sub_bytes(state);
        if (in_chi_tiet) in_trang_thai_hex("Sau SubBytes", state);

        shift_rows(state);
        if (in_chi_tiet) in_trang_thai_hex("Sau ShiftRows", state);

        mix_columns(state);
        if (in_chi_tiet) in_trang_thai_hex("Sau MixColumns", state);

        if (in_chi_tiet) {
            printf("      + %-22s: ", "Khoa vong k_i");
            in_chuoi_16byte_hex(khoa_vong[vong]);
            printf("\n");
        }

        add_round_key(state, khoa_vong[vong]);
        if (in_chi_tiet) {
            char nhan_ket_thuc[32];
            snprintf(nhan_ket_thuc, sizeof(nhan_ket_thuc), "Het vong %d", vong);
            in_trang_thai_hex(nhan_ket_thuc, state);
        }
    }

    if (in_chi_tiet) printf("    [Vong 10 - Vong cuoi (bo qua MixColumns)]\n");

    sub_bytes(state);
    if (in_chi_tiet) in_trang_thai_hex("Sau SubBytes", state);

    shift_rows(state);
    if (in_chi_tiet) in_trang_thai_hex("Sau ShiftRows", state);

    if (in_chi_tiet) {
        printf("      + %-22s: ", "Khoa vong k_10");
        in_chuoi_16byte_hex(khoa_vong[10]);
        printf("\n");
    }

    add_round_key(state, khoa_vong[10]);
    if (in_chi_tiet) {
        in_trang_thai_hex("Het vong 10 (Dau ra)", state);
        printf("    Ma tran trang thai cuoi cung:\n");
        in_ma_tran_4x4(state);
        printf("\n");
    }

    tach_ma_tran_thanh_16byte(state, ban_ma);
}

void giai_ma_aes128(const uint8_t ban_ma[16], const uint8_t khoa[16],
                    uint8_t ban_ro[16], int in_chi_tiet) {
    uint8_t khoa_vong[11][16];
    mo_rong_khoa(khoa, khoa_vong, in_chi_tiet);

    uint8_t state[4][4];
    ghep_16byte_thanh_ma_tran(ban_ma, state);

    if (in_chi_tiet) {
        printf("\n  --- [GIAI MA AES-128: 10 VONG BIEN DOI NGUOC] ---\n");
        in_trang_thai_hex("Ban ma vao (128-bit)", state);
        printf("    Ma tran trang thai ban ma:\n");
        in_ma_tran_4x4(state);
    }

    add_round_key(state, khoa_vong[10]);
    if (in_chi_tiet) {
        printf("    [Khoi tao] Cong khoa k_10:\n");
        in_trang_thai_hex("Ban ma ^ k_10", state);
    }

    for (int vong = SO_VONG_NR - 1; vong >= 1; vong--) {
        if (in_chi_tiet) printf("    [Vong nguoc %2d]\n", vong);

        inv_shift_rows(state);
        if (in_chi_tiet) in_trang_thai_hex("Sau InvShiftRows", state);

        inv_sub_bytes(state);
        if (in_chi_tiet) in_trang_thai_hex("Sau InvSubBytes", state);

        if (in_chi_tiet) {
            printf("      + %-22s: ", "Khoa vong k_i");
            in_chuoi_16byte_hex(khoa_vong[vong]);
            printf("\n");
        }

        add_round_key(state, khoa_vong[vong]);
        if (in_chi_tiet) in_trang_thai_hex("Sau AddRoundKey", state);

        inv_mix_columns(state);
        if (in_chi_tiet) in_trang_thai_hex("Sau InvMixColumns", state);
    }

    if (in_chi_tiet) printf("    [Buoc cuoi - Giai ma vong 0 (bo qua InvMixColumns)]\n");

    inv_shift_rows(state);
    if (in_chi_tiet) in_trang_thai_hex("Sau InvShiftRows", state);

    inv_sub_bytes(state);
    if (in_chi_tiet) in_trang_thai_hex("Sau InvSubBytes", state);

    if (in_chi_tiet) {
        printf("      + %-22s: ", "Khoa vong k_0");
        in_chuoi_16byte_hex(khoa_vong[0]);
        printf("\n");
    }

    add_round_key(state, khoa_vong[0]);
    if (in_chi_tiet) {
        in_trang_thai_hex("Sau k_0 (Ban ro)", state);
        printf("    Ma tran trang thai giai ma:\n");
        in_ma_tran_4x4(state);
        printf("\n");
    }

    tach_ma_tran_thanh_16byte(state, ban_ro);
}

/* =========================================================================
 * PHẦN 5: ĐỆM DỮ LIỆU PKCS#7 (CHO KHỐI 16 BYTE) & TĂNG BỘ ĐẾM
 * ========================================================================= */

size_t aes_pkcs7_pad(const uint8_t *dau_vao, size_t do_dai, uint8_t *dau_ra) {
    uint8_t so_byte_dem = (uint8_t)(AES_BLOCK_SIZE - (do_dai % AES_BLOCK_SIZE));
    memcpy(dau_ra, dau_vao, do_dai);
    memset(dau_ra + do_dai, so_byte_dem, so_byte_dem);
    return do_dai + so_byte_dem;
}

size_t aes_pkcs7_unpad(const uint8_t *dau_vao, size_t do_dai) {
    if (do_dai == 0 || do_dai % AES_BLOCK_SIZE != 0) return 0;
    uint8_t so_byte_dem = dau_vao[do_dai - 1];
    if (so_byte_dem == 0 || so_byte_dem > AES_BLOCK_SIZE || so_byte_dem > do_dai) return 0;

    for (size_t i = 0; i < so_byte_dem; i++) {
        if (dau_vao[do_dai - 1 - i] != so_byte_dem) return 0;
    }
    return do_dai - so_byte_dem;
}

void aes_tang_counter(uint8_t counter[16]) {
    for (int i = 15; i >= 0; i--) {
        if (++counter[i] != 0) break;
    }
}

/* =========================================================================
 * PHẦN 6: CHẾ ĐỘ CBC & CTR (4 HÀM MÃ HÓA VÀ GIẢI MÃ ĐỘC LẬP)
 * ========================================================================= */

size_t aes128_cbc_encrypt(const uint8_t *ban_ro, size_t do_dai_ro,
                          const uint8_t khoa[16], const uint8_t iv[16],
                          uint8_t *ban_ma, int in_trang_thai) {
    size_t do_dai_dem = ((do_dai_ro / AES_BLOCK_SIZE) + 1) * AES_BLOCK_SIZE;
    uint8_t *bo_dem = (uint8_t *)malloc(do_dai_dem);
    if (!bo_dem) return 0;

    aes_pkcs7_pad(ban_ro, do_dai_ro, bo_dem);
    size_t so_khoi = do_dai_dem / AES_BLOCK_SIZE;
    uint8_t byte_dem = bo_dem[do_dai_dem - 1];

    if (in_trang_thai) {
        printf(">>> [BAT DAU MA HOA AES-128-CBC] <<<\n");
        printf("Do dai goc : %zu byte | Dem PKCS#7: %u byte gia tri 0x%02X => Tong: %zu byte (%zu khoi)\n",
               do_dai_ro, byte_dem, byte_dem, do_dai_dem, so_khoi);
        printf("IV (c_0)   : "); in_chuoi_16byte_hex(iv); printf("\n\n");
    }

    uint8_t khoi_truoc[16], dau_vao[16];
    memcpy(khoi_truoc, iv, 16);

    for (size_t k = 0; k < so_khoi; k++) {
        const uint8_t *m_i = &bo_dem[k * AES_BLOCK_SIZE];
        uint8_t *c_i = &ban_ma[k * AES_BLOCK_SIZE];

        for (int i = 0; i < 16; i++) dau_vao[i] = m_i[i] ^ khoi_truoc[i];

        if (in_trang_thai) {
            printf("========================================================================\n");
            printf("[AES-CBC ENC | Khoi %zu/%zu]\n", k + 1, so_khoi);
            printf("  Ban ro m_%zu         : ", k + 1); in_chuoi_16byte_hex(m_i); printf("\n");
            printf("  Vector c_%zu         : ", k); in_chuoi_16byte_hex(khoi_truoc); printf("\n");
            printf("  m_%zu ^ c_%zu          : ", k + 1, k); in_chuoi_16byte_hex(dau_vao); printf("\n");
        }

        ma_hoa_aes128(dau_vao, khoa, c_i, in_trang_thai);
        memcpy(khoi_truoc, c_i, 16);

        if (in_trang_thai) {
            printf("  => Khoi ma c_%zu     : ", k + 1); in_chuoi_16byte_hex(c_i); printf("\n\n");
        }
    }

    free(bo_dem);
    return do_dai_dem;
}

size_t aes128_cbc_decrypt(const uint8_t *ban_ma, size_t do_dai_ma,
                          const uint8_t khoa[16], const uint8_t iv[16],
                          uint8_t *ban_ro, int in_trang_thai) {
    if (do_dai_ma == 0 || do_dai_ma % AES_BLOCK_SIZE != 0) return 0;

    size_t so_khoi = do_dai_ma / AES_BLOCK_SIZE;
    uint8_t *bo_dem = (uint8_t *)malloc(do_dai_ma);
    if (!bo_dem) return 0;

    if (in_trang_thai) {
        printf(">>> [BAT DAU GIAI MA AES-128-CBC] <<<\n");
        printf("Do dai ban ma : %zu byte (%zu khoi) | IV (c_0): ", do_dai_ma, so_khoi);
        in_chuoi_16byte_hex(iv);
        printf("\n\n");
    }

    uint8_t khoi_truoc[16], giai_loi[16];
    memcpy(khoi_truoc, iv, 16);

    for (size_t k = 0; k < so_khoi; k++) {
        const uint8_t *c_i = &ban_ma[k * AES_BLOCK_SIZE];
        uint8_t *m_i = &bo_dem[k * AES_BLOCK_SIZE];

        if (in_trang_thai) {
            printf("========================================================================\n");
            printf("[AES-CBC DEC | Khoi %zu/%zu]\n", k + 1, so_khoi);
            printf("  Khoi ma c_%zu        : ", k + 1); in_chuoi_16byte_hex(c_i); printf("\n");
            printf("  Vector c_%zu         : ", k); in_chuoi_16byte_hex(khoi_truoc); printf("\n");
        }

        giai_ma_aes128(c_i, khoa, giai_loi, in_trang_thai);
        for (int i = 0; i < 16; i++) m_i[i] = giai_loi[i] ^ khoi_truoc[i];
        memcpy(khoi_truoc, c_i, 16);

        if (in_trang_thai) {
            printf("  D_k(c_%zu)           : ", k + 1); in_chuoi_16byte_hex(giai_loi); printf("\n");
            printf("  => Ban ro m_%zu      : ", k + 1); in_chuoi_16byte_hex(m_i); printf("\n\n");
        }
    }

    size_t do_dai_goc = aes_pkcs7_unpad(bo_dem, do_dai_ma);
    if (do_dai_goc > 0) {
        memcpy(ban_ro, bo_dem, do_dai_goc);
        ban_ro[do_dai_goc] = '\0';
        if (in_trang_thai) {
            printf("Go dem PKCS#7: Bo %zu byte dem (0x%02X) => Con lai %zu byte goc.\n\n",
                   do_dai_ma - do_dai_goc, bo_dem[do_dai_ma - 1], do_dai_goc);
        }
    }

    free(bo_dem);
    return do_dai_goc;
}

size_t aes128_ctr_encrypt(const uint8_t *ban_ro, size_t do_dai_ro,
                          const uint8_t khoa[16], const uint8_t iv_counter[16],
                          uint8_t *ban_ma, int in_trang_thai) {
    uint8_t counter[16], dong_khoa[16];
    memcpy(counter, iv_counter, 16);

    if (in_trang_thai) {
        printf(">>> [BAT DAU MA HOA AES-128-CTR (KHONG CAN DEM)] <<<\n");
        printf("Do dai goc : %zu byte | Counter khoi dau: ", do_dai_ro);
        in_chuoi_16byte_hex(iv_counter);
        printf("\n\n");
    }

    size_t da_xu_ly = 0, khoi_idx = 0;
    while (da_xu_ly < do_dai_ro) {
        size_t con_lai = do_dai_ro - da_xu_ly;
        size_t so_byte = (con_lai < AES_BLOCK_SIZE) ? con_lai : AES_BLOCK_SIZE;

        if (in_trang_thai) {
            printf("========================================================================\n");
            printf("[AES-CTR ENC | Khoi %zu (%zu byte)]\n", khoi_idx + 1, so_byte);
            printf("  Counter_%zu          : ", khoi_idx + 1); in_chuoi_16byte_hex(counter); printf("\n");
            printf("  Ban ro m_%zu         : ", khoi_idx + 1);
            in_mang_byte_hex(&ban_ro[da_xu_ly], so_byte);
            printf("\n");
        }

        ma_hoa_aes128(counter, khoa, dong_khoa, in_trang_thai);

        for (size_t i = 0; i < so_byte; i++) {
            ban_ma[da_xu_ly + i] = ban_ro[da_xu_ly + i] ^ dong_khoa[i];
        }

        if (in_trang_thai) {
            printf("  Keystream E_k(Ctr) : "); in_chuoi_16byte_hex(dong_khoa); printf("\n");
            printf("  => Ban ma c_%zu      : ", khoi_idx + 1);
            in_mang_byte_hex(&ban_ma[da_xu_ly], so_byte);
            printf("\n\n");
        }

        aes_tang_counter(counter);
        da_xu_ly += so_byte;
        khoi_idx++;
    }
    return do_dai_ro;
}

size_t aes128_ctr_decrypt(const uint8_t *ban_ma, size_t do_dai_ma,
                          const uint8_t khoa[16], const uint8_t iv_counter[16],
                          uint8_t *ban_ro, int in_trang_thai) {
    uint8_t counter[16], dong_khoa[16];
    memcpy(counter, iv_counter, 16);

    if (in_trang_thai) {
        printf(">>> [BAT DAU GIAI MA AES-128-CTR (DUNG LAI HAM MA HOA E_k)] <<<\n");
        printf("Do dai ma  : %zu byte | Counter khoi dau: ", do_dai_ma);
        in_chuoi_16byte_hex(iv_counter);
        printf("\n\n");
    }

    size_t da_xu_ly = 0, khoi_idx = 0;
    while (da_xu_ly < do_dai_ma) {
        size_t con_lai = do_dai_ma - da_xu_ly;
        size_t so_byte = (con_lai < AES_BLOCK_SIZE) ? con_lai : AES_BLOCK_SIZE;

        if (in_trang_thai) {
            printf("========================================================================\n");
            printf("[AES-CTR DEC | Khoi %zu (%zu byte)]\n", khoi_idx + 1, so_byte);
            printf("  Counter_%zu          : ", khoi_idx + 1); in_chuoi_16byte_hex(counter); printf("\n");
            printf("  Ban ma c_%zu         : ", khoi_idx + 1);
            in_mang_byte_hex(&ban_ma[da_xu_ly], so_byte);
            printf("\n");
        }

        ma_hoa_aes128(counter, khoa, dong_khoa, in_trang_thai);

        for (size_t i = 0; i < so_byte; i++) {
            ban_ro[da_xu_ly + i] = ban_ma[da_xu_ly + i] ^ dong_khoa[i];
        }

        if (in_trang_thai) {
            printf("  Keystream E_k(Ctr) : "); in_chuoi_16byte_hex(dong_khoa); printf("\n");
            printf("  => Ban ro m_%zu      : ", khoi_idx + 1);
            in_mang_byte_hex(&ban_ro[da_xu_ly], so_byte);
            printf("\n\n");
        }

        aes_tang_counter(counter);
        da_xu_ly += so_byte;
        khoi_idx++;
    }
    ban_ro[do_dai_ma] = '\0';
    return do_dai_ma;
}

/* =========================================================================
 * PHẦN 7: CHƯƠNG TRÌNH CHÍNH KIỂM ĐỊNH TOÀN BỘ QUÁ TRÌNH
 * ========================================================================= */

int main(void) {
    uint8_t ban_ro_mau[16] = {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11
    };
    uint8_t khoa[16] = {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    uint8_t iv[16] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F
    };
    uint8_t counter0[16] = {
        0xF0, 0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };

    uint8_t ban_ma_1khoi[16], giai_ma_1khoi[16];

    printf("########################################################################\n");
    printf("# PHAN 1: KIEM DINH 1 KHOI 128-BIT AES-128 (CHI TIET 10 VONG MA & GIAI) #\n");
    printf("########################################################################\n");
    printf("Ban ro (128-bit) : "); in_chuoi_16byte_hex(ban_ro_mau); printf("\n");
    printf("Khoa   (128-bit) : "); in_chuoi_16byte_hex(khoa); printf("\n");

    ma_hoa_aes128(ban_ro_mau, khoa, ban_ma_1khoi, 1);
    giai_ma_aes128(ban_ma_1khoi, khoa, giai_ma_1khoi, 1);

    printf(">>> TONG KET KIEM DINH 1 KHOI AES-128 <<<\n");
    printf("Ban ro dau vao   : "); in_chuoi_16byte_hex(ban_ro_mau); printf("\n");
    printf("Khoa 128-bit     : "); in_chuoi_16byte_hex(khoa); printf("\n");
    printf("Ban ma tinh duoc : "); in_chuoi_16byte_hex(ban_ma_1khoi); printf("\n");
    printf("Ban giai ma      : "); in_chuoi_16byte_hex(giai_ma_1khoi); printf("\n");
    printf("Kiem tra giai ma : %s\n\n",
           (memcmp(giai_ma_1khoi, ban_ro_mau, 16) == 0) ? "PASS - KHOP BAN RO GOC" : "FAIL");

    const char *van_ban = "Bai tap lon Mat ma va An toan mang - Nhom 5 - Hoang Gia Bao!";
    size_t len = strlen(van_ban);
    uint8_t ma_cbc[256], giai_cbc[256];
    uint8_t ma_ctr[256], giai_ctr[256];

    printf("########################################################################\n");
    printf("# PHAN 2: KIEM DINH AES-128 CHE DO CBC & CTR VOI CHUOI TEXT BAT KY (%zuB)#\n", len);
    printf("########################################################################\n");
    printf("Chuoi goc : \"%s\"\n\n", van_ban);

    size_t len_ma_cbc = aes128_cbc_encrypt((const uint8_t *)van_ban, len, khoa, iv, ma_cbc, 1);
    printf("Chuoi ban ma AES-CBC (%zu byte Hex): ", len_ma_cbc);
    in_mang_byte_hex(ma_cbc, len_ma_cbc);
    printf("\n\n");

    size_t len_gm_cbc = aes128_cbc_decrypt(ma_cbc, len_ma_cbc, khoa, iv, giai_cbc, 1);
    printf(">>> TONG KET AES-CBC: \"%s\" (%zuB -> %zuB ma -> %zuB giai) [%s]\n\n",
           giai_cbc, len, len_ma_cbc, len_gm_cbc,
           (len_gm_cbc == len && memcmp(van_ban, giai_cbc, len) == 0) ? "PASS" : "FAIL");

    size_t len_ma_ctr = aes128_ctr_encrypt((const uint8_t *)van_ban, len, khoa, counter0, ma_ctr, 1);
    printf("Chuoi ban ma AES-CTR (%zu byte Hex): ", len_ma_ctr);
    in_mang_byte_hex(ma_ctr, len_ma_ctr);
    printf("\n\n");

    size_t len_gm_ctr = aes128_ctr_decrypt(ma_ctr, len_ma_ctr, khoa, counter0, giai_ctr, 1);
    printf(">>> TONG KET AES-CTR: \"%s\" (%zuB -> %zuB ma -> %zuB giai) [%s]\n",
           giai_ctr, len, len_ma_ctr, len_gm_ctr,
           (len_gm_ctr == len && memcmp(van_ban, giai_ctr, len) == 0) ? "PASS" : "FAIL");

    return 0;
}