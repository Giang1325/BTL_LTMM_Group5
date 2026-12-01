#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define DES_BLOCK_SIZE 8

/* =========================================================================
 * PHẦN 1: CÁC BẢNG HẰNG SỐ CHUẨN FIPS 46 CỦA THUẬT TOÁN DES
 * ========================================================================= */

static const uint8_t BANG_IP[64] = {
    58, 50, 42, 34, 26, 18, 10,  2,
    60, 52, 44, 36, 28, 20, 12,  4,
    62, 54, 46, 38, 30, 22, 14,  6,
    64, 56, 48, 40, 32, 24, 16,  8,
    57, 49, 41, 33, 25, 17,  9,  1,
    59, 51, 43, 35, 27, 19, 11,  3,
    61, 53, 45, 37, 29, 21, 13,  5,
    63, 55, 47, 39, 31, 23, 15,  7
};

static const uint8_t BANG_IP_NGUOC[64] = {
    40,  8, 48, 16, 56, 24, 64, 32,
    39,  7, 47, 15, 55, 23, 63, 31,
    38,  6, 46, 14, 54, 22, 62, 30,
    37,  5, 45, 13, 53, 21, 61, 29,
    36,  4, 44, 12, 52, 20, 60, 28,
    35,  3, 43, 11, 51, 19, 59, 27,
    34,  2, 42, 10, 50, 18, 58, 26,
    33,  1, 41,  9, 49, 17, 57, 25
};

static const uint8_t BANG_PC1[56] = {
    57, 49, 41, 33, 25, 17,  9,
     1, 58, 50, 42, 34, 26, 18,
    10,  2, 59, 51, 43, 35, 27,
    19, 11,  3, 60, 52, 44, 36,
    63, 55, 47, 39, 31, 23, 15,
     7, 62, 54, 46, 38, 30, 22,
    14,  6, 61, 53, 45, 37, 29,
    21, 13,  5, 28, 20, 12,  4
};

static const uint8_t BANG_PC2[48] = {
    14, 17, 11, 24,  1,  5,  3, 28,
    15,  6, 21, 10, 23, 19, 12,  4,
    26,  8, 16,  7, 27, 20, 13,  2,
    41, 52, 31, 37, 47, 55, 30, 40,
    51, 45, 33, 48, 44, 49, 39, 56,
    34, 53, 46, 42, 50, 36, 29, 32
};

static const uint8_t SO_BIT_DICH[16] = {
    1, 1, 2, 2, 2, 2, 2, 2,
    1, 2, 2, 2, 2, 2, 2, 1
};

static const uint8_t BANG_EP[48] = {
    32,  1,  2,  3,  4,  5,
     4,  5,  6,  7,  8,  9,
     8,  9, 10, 11, 12, 13,
    12, 13, 14, 15, 16, 17,
    16, 17, 18, 19, 20, 21,
    20, 21, 22, 23, 24, 25,
    24, 25, 26, 27, 28, 29,
    28, 29, 30, 31, 32,  1
};

static const uint8_t BANG_P[32] = {
    16,  7, 20, 21,
    29, 12, 28, 17,
     1, 15, 23, 26,
     5, 18, 31, 10,
     2,  8, 24, 14,
    32, 27,  3,  9,
    19, 13, 30,  6,
    22, 11,  4, 25
};

static const uint8_t HOP_S[8][4][16] = {
    {
        {14,  4, 13,  1,  2, 15, 11,  8,  3, 10,  6, 12,  5,  9,  0,  7},
        { 0, 15,  7,  4, 14,  2, 13,  1, 10,  6, 12, 11,  9,  5,  3,  8},
        { 4,  1, 14,  8, 13,  6,  2, 11, 15, 12,  9,  7,  3, 10,  5,  0},
        {15, 12,  8,  2,  4,  9,  1,  7,  5, 11,  3, 14, 10,  0,  6, 13}
    },
    {
        {15,  1,  8, 14,  6, 11,  3,  4,  9,  7,  2, 13, 12,  0,  5, 10},
        { 3, 13,  4,  7, 15,  2,  8, 14, 12,  0,  1, 10,  6,  9, 11,  5},
        { 0, 14,  7, 11, 10,  4, 13,  1,  5,  8, 12,  6,  9,  3,  2, 15},
        {13,  8, 10,  1,  3, 15,  4,  2, 11,  6,  7, 12,  0,  5, 14,  9}
    },
    {
        {10,  0,  9, 14,  6,  3, 15,  5,  1, 13, 12,  7, 11,  4,  2,  8},
        {13,  7,  0,  9,  3,  4,  6, 10,  2,  8,  5, 14, 12, 11, 15,  1},
        {13,  6,  4,  9,  8, 15,  3,  0, 11,  1,  2, 12,  5, 10, 14,  7},
        { 1, 10, 13,  0,  6,  9,  8,  7,  4, 15, 14,  3, 11,  5,  2, 12}
    },
    {
        { 7, 13, 14,  3,  0,  6,  9, 10,  1,  2,  8,  5, 11, 12,  4, 15},
        {13,  8, 11,  5,  6, 15,  0,  3,  4,  7,  2, 12,  1, 10, 14,  9},
        {10,  6,  9,  0, 12, 11,  7, 13, 15,  1,  3, 14,  5,  2,  8,  4},
        { 3, 15,  0,  6, 10,  1, 13,  8,  9,  4,  5, 11, 12,  7,  2, 14}
    },
    {
        { 2, 12,  4,  1,  7, 10, 11,  6,  8,  5,  3, 15, 13,  0, 14,  9},
        {14, 11,  2, 12,  4,  7, 13,  1,  5,  0, 15, 10,  3,  9,  8,  6},
        { 4,  2,  1, 11, 10, 13,  7,  8, 15,  9, 12,  5,  6,  3,  0, 14},
        {11,  8, 12,  7,  1, 14,  2, 13,  6, 15,  0,  9, 10,  4,  5,  3}
    },
    {
        {12,  1, 10, 15,  9,  2,  6,  8,  0, 13,  3,  4, 14,  7,  5, 11},
        {10, 15,  4,  2,  7, 12,  9,  5,  6,  1, 13, 14,  0, 11,  3,  8},
        { 9, 14, 15,  5,  2,  8, 12,  3,  7,  0,  4, 10,  1, 13, 11,  6},
        { 4,  3,  2, 12,  9,  5, 15, 10, 11, 14,  1,  7,  6,  0,  8, 13}
    },
    {
        { 4, 11,  2, 14, 15,  0,  8, 13,  3, 12,  9,  7,  5, 10,  6,  1},
        {13,  0, 11,  7,  4,  9,  1, 10, 14,  3,  5, 12,  2, 15,  8,  6},
        { 1,  4, 11, 13, 12,  3,  7, 14, 10, 15,  6,  8,  0,  5,  9,  2},
        { 6, 11, 13,  8,  1,  4, 10,  7,  9,  5,  0, 15, 14,  2,  3, 12}
    },
    {
        {13,  2,  8,  4,  6, 15, 11,  1, 10,  9,  3, 14,  5,  0, 12,  7},
        { 1, 15, 13,  8, 10,  3,  7,  4, 12,  5,  6, 11,  0, 14,  9,  2},
        { 7, 11,  4,  1,  9, 12, 14,  2,  0,  6, 10, 13, 15,  3,  5,  8},
        { 2,  1, 14,  7,  4, 10,  8, 13, 15, 12,  9,  0,  3,  5,  6, 11}
    }
};

/* =========================================================================
 * PHẦN 2: CÁC HÀM THAO TÁC BIT, HIỂN THỊ & CHUYỂN ĐỔI KHỐI 8 BYTE
 * ========================================================================= */

uint64_t hoan_vi(uint64_t dau_vao, const uint8_t *bang, int so_bit_vao, int so_bit_ra) {
    uint64_t ket_qua = 0;
    for (int i = 0; i < so_bit_ra; i++) {
        uint8_t vi_tri = bang[i];
        uint64_t bit = (dau_vao >> (so_bit_vao - vi_tri)) & 1ULL;
        ket_qua = (ket_qua << 1) | bit;
    }
    return ket_qua;
}

uint32_t dich_vong_trai_28(uint32_t thanh_ghi, uint8_t so_bit) {
    thanh_ghi &= 0x0FFFFFFF;
    return ((thanh_ghi << so_bit) | (thanh_ghi >> (28 - so_bit))) & 0x0FFFFFFF;
}

uint64_t ghep_8byte_thanh_khoi(const uint8_t buf[8]) {
    uint64_t khoi = 0;
    for (int i = 0; i < 8; i++) {
        khoi = (khoi << 8) | buf[i];
    }
    return khoi;
}

void tach_khoi_thanh_8byte(uint64_t khoi, uint8_t buf[8]) {
    for (int i = 7; i >= 0; i--) {
        buf[i] = (uint8_t)(khoi & 0xFF);
        khoi >>= 8;
    }
}

void in_mang_byte_hex(const uint8_t *du_lieu, size_t do_dai) {
    for (size_t i = 0; i < do_dai; i++) {
        printf("%02X ", du_lieu[i]);
    }
}

/* =========================================================================
 * PHẦN 3: LẬP LỊCH KHÓA (KEY SCHEDULE: 64 BIT -> 16 KHÓA VÒNG 48 BIT)
 * ========================================================================= */

void sinh_khoa_con(uint64_t khoa_64, uint64_t khoa_vong[16], int in_chi_tiet) {
    uint64_t sau_pc1 = hoan_vi(khoa_64, BANG_PC1, 64, 56);
    uint32_t C = (uint32_t)(sau_pc1 >> 28);
    uint32_t D = (uint32_t)(sau_pc1 & 0x0FFFFFFF);

    if (in_chi_tiet) {
        printf("\n  --- [LAP LICH KHOA DES - KEY SCHEDULE] ---\n");
        printf("  Khoa goc K (64-bit) : %016llX\n", (unsigned long long)khoa_64);
        printf("  Sau PC1 (56-bit)    : %014llX  =>  C0 = %07X | D0 = %07X\n",
               (unsigned long long)sau_pc1, C, D);
        printf("  ----------------------------------------------------------------------\n");
        printf("  Vong | Dich |    C_i    |    D_i    |   Khoa vong k_i (48-bit Hex)\n");
        printf("  ----------------------------------------------------------------------\n");
    }

    for (int vong = 0; vong < 16; vong++) {
        C = dich_vong_trai_28(C, SO_BIT_DICH[vong]);
        D = dich_vong_trai_28(D, SO_BIT_DICH[vong]);
        uint64_t cap_CD = ((uint64_t)C << 28) | D;
        khoa_vong[vong] = hoan_vi(cap_CD, BANG_PC2, 56, 48);

        if (in_chi_tiet) {
            printf("   %2d  |  %d   |  %07X  |  %07X  |  %012llX\n",
                   vong + 1, SO_BIT_DICH[vong], C, D,
                   (unsigned long long)khoa_vong[vong]);
        }
    }
}

/* =========================================================================
 * PHẦN 4: MÃ HÓA & GIẢI MÃ 1 KHỐI LÕI 64-BIT DES
 * ========================================================================= */

uint32_t ham_vong_f(uint32_t R_truoc, uint64_t k_vong, int in_chi_tiet) {
    uint64_t sau_ep = hoan_vi(R_truoc, BANG_EP, 32, 48);
    uint64_t sau_xor = sau_ep ^ k_vong;

    uint32_t sau_sbox = 0;
    for (int j = 0; j < 8; j++) {
        uint8_t cum_6bit = (uint8_t)((sau_xor >> (42 - j * 6)) & 0x3F);
        uint8_t hang = ((cum_6bit & 0x20) >> 4) | (cum_6bit & 0x01);
        uint8_t cot  = (cum_6bit >> 1) & 0x0F;
        sau_sbox = (sau_sbox << 4) | HOP_S[j][hang][cot];
    }

    uint32_t ket_qua_f = (uint32_t)hoan_vi(sau_sbox, BANG_P, 32, 32);

    if (in_chi_tiet) {
        printf("      + EP(R)       (48-bit): %012llX\n", (unsigned long long)sau_ep);
        printf("      + EP(R) ^ k_i (48-bit): %012llX\n", (unsigned long long)sau_xor);
        printf("      + Sau S-box   (32-bit): %08X\n", sau_sbox);
        printf("      + Sau P = f() (32-bit): %08X\n", ket_qua_f);
    }
    return ket_qua_f;
}

uint64_t ma_hoa_des(uint64_t ban_ro, uint64_t khoa_64, int in_chi_tiet) {
    uint64_t khoa_vong[16];
    sinh_khoa_con(khoa_64, khoa_vong, in_chi_tiet);

    uint64_t sau_ip = hoan_vi(ban_ro, BANG_IP, 64, 64);
    uint32_t L = (uint32_t)(sau_ip >> 32);
    uint32_t R = (uint32_t)(sau_ip & 0xFFFFFFFF);

    if (in_chi_tiet) {
        printf("\n  --- [MA HOA DES 16 VONG FEISTEL] ---\n");
        printf("  Dau vao (64-bit)    : %016llX\n", (unsigned long long)ban_ro);
        printf("  Sau IP  (64-bit)    : %016llX  =>  L0 = %08X | R0 = %08X\n",
               (unsigned long long)sau_ip, L, R);
    }

    for (int vong = 0; vong < 16; vong++) {
        uint32_t L_cu = L;
        uint32_t R_cu = R;

        if (in_chi_tiet) {
            printf("    [Vong %2d] Khoa k_%d = %012llX | Vao: L_%d = %08X, R_%d = %08X\n",
                   vong + 1, vong + 1, (unsigned long long)khoa_vong[vong],
                   vong, L_cu, vong, R_cu);
        }

        uint32_t f_ra = ham_vong_f(R_cu, khoa_vong[vong], in_chi_tiet);
        L = R_cu;
        R = L_cu ^ f_ra;

        if (in_chi_tiet) {
            printf("      => Ra Vong %2d: L_%d = %08X | R_%d = %08X\n",
                   vong + 1, vong + 1, L, vong + 1, R);
        }
    }

    uint64_t doi_cho_cuoi = ((uint64_t)R << 32) | L;
    uint64_t ban_ma = hoan_vi(doi_cho_cuoi, BANG_IP_NGUOC, 64, 64);

    if (in_chi_tiet) {
        printf("  Doi cho R16L16      : %016llX\n", (unsigned long long)doi_cho_cuoi);
        printf("  Sau IP^-1 (Dau ra)  : %016llX\n\n", (unsigned long long)ban_ma);
    }
    return ban_ma;
}

uint64_t giai_ma_des(uint64_t ban_ma, uint64_t khoa_64, int in_chi_tiet) {
    uint64_t khoa_vong[16];
    sinh_khoa_con(khoa_64, khoa_vong, in_chi_tiet);

    uint64_t sau_ip = hoan_vi(ban_ma, BANG_IP, 64, 64);
    uint32_t L = (uint32_t)(sau_ip >> 32);
    uint32_t R = (uint32_t)(sau_ip & 0xFFFFFFFF);

    if (in_chi_tiet) {
        printf("\n  --- [GIAI MA DES 16 VONG FEISTEL (KHOA NGUOC k_16 -> k_1)] ---\n");
        printf("  Ban ma vao (64-bit) : %016llX\n", (unsigned long long)ban_ma);
        printf("  Sau IP     (64-bit) : %016llX  =>  L0 = %08X | R0 = %08X\n",
               (unsigned long long)sau_ip, L, R);
    }

    for (int buoc = 0; buoc < 16; buoc++) {
        int idx_khoa = 15 - buoc;
        uint32_t L_cu = L;
        uint32_t R_cu = R;

        if (in_chi_tiet) {
            printf("    [Buoc %2d] Dung k_%d = %012llX | Vao: L_%d = %08X, R_%d = %08X\n",
                   buoc + 1, idx_khoa + 1, (unsigned long long)khoa_vong[idx_khoa],
                   buoc, L_cu, buoc, R_cu);
        }

        uint32_t f_ra = ham_vong_f(R_cu, khoa_vong[idx_khoa], in_chi_tiet);
        L = R_cu;
        R = L_cu ^ f_ra;

        if (in_chi_tiet) {
            printf("      => Ra Buoc %2d: L_%d = %08X | R_%d = %08X\n",
                   buoc + 1, buoc + 1, L, buoc + 1, R);
        }
    }

    uint64_t doi_cho_cuoi = ((uint64_t)R << 32) | L;
    uint64_t ban_ro = hoan_vi(doi_cho_cuoi, BANG_IP_NGUOC, 64, 64);

    if (in_chi_tiet) {
        printf("  Doi cho cuoi        : %016llX\n", (unsigned long long)doi_cho_cuoi);
        printf("  Sau IP^-1 (Ban ro)  : %016llX\n\n", (unsigned long long)ban_ro);
    }
    return ban_ro;
}

/* =========================================================================
 * PHẦN 5: ĐỆM DỮ LIỆU PKCS#5 (CHO KHỐI 8 BYTE)
 * ========================================================================= */

size_t des_pkcs5_pad(const uint8_t *dau_vao, size_t do_dai, uint8_t *dau_ra) {
    uint8_t so_byte_dem = (uint8_t)(DES_BLOCK_SIZE - (do_dai % DES_BLOCK_SIZE));
    memcpy(dau_ra, dau_vao, do_dai);
    memset(dau_ra + do_dai, so_byte_dem, so_byte_dem);
    return do_dai + so_byte_dem;
}

size_t des_pkcs5_unpad(const uint8_t *dau_vao, size_t do_dai) {
    if (do_dai == 0 || do_dai % DES_BLOCK_SIZE != 0) return 0;
    uint8_t so_byte_dem = dau_vao[do_dai - 1];
    if (so_byte_dem == 0 || so_byte_dem > DES_BLOCK_SIZE || so_byte_dem > do_dai) return 0;

    for (size_t i = 0; i < so_byte_dem; i++) {
        if (dau_vao[do_dai - 1 - i] != so_byte_dem) return 0;
    }
    return do_dai - so_byte_dem;
}

/* =========================================================================
 * PHẦN 6: CHẾ ĐỘ CBC & CTR (4 HÀM MÃ HÓA VÀ GIẢI MÃ ĐỘC LẬP)
 * ========================================================================= */

size_t des_cbc_encrypt(const uint8_t *ban_ro, size_t do_dai_ro,
                       uint64_t khoa_64, uint64_t iv,
                       uint8_t *ban_ma, int in_trang_thai) {
    size_t do_dai_dem = ((do_dai_ro / DES_BLOCK_SIZE) + 1) * DES_BLOCK_SIZE;
    uint8_t *bo_dem = (uint8_t *)malloc(do_dai_dem);
    if (!bo_dem) return 0;

    des_pkcs5_pad(ban_ro, do_dai_ro, bo_dem);
    size_t so_khoi = do_dai_dem / DES_BLOCK_SIZE;
    uint8_t byte_dem = bo_dem[do_dai_dem - 1];

    if (in_trang_thai) {
        printf(">>> [BAT DAU MA HOA DES-CBC] <<<\n");
        printf("Do dai goc : %zu byte | Dem PKCS#5: %u byte gia tri 0x%02X => Tong: %zu byte (%zu khoi)\n",
               do_dai_ro, byte_dem, byte_dem, do_dai_dem, so_khoi);
        printf("IV (c_0)   : %016llX\n\n", (unsigned long long)iv);
    }

    uint64_t khoi_truoc = iv;
    for (size_t k = 0; k < so_khoi; k++) {
        uint64_t m_i = ghep_8byte_thanh_khoi(&bo_dem[k * DES_BLOCK_SIZE]);
        uint64_t dau_vao = m_i ^ khoi_truoc;

        if (in_trang_thai) {
            printf("========================================================================\n");
            printf("[DES-CBC ENC | Khoi %zu/%zu]\n", k + 1, so_khoi);
            printf("  Ban ro m_%zu         : %016llX\n", k + 1, (unsigned long long)m_i);
            printf("  Vector c_%zu         : %016llX\n", k, (unsigned long long)khoi_truoc);
            printf("  m_%zu ^ c_%zu          : %016llX\n", k + 1, k, (unsigned long long)dau_vao);
        }

        uint64_t c_i = ma_hoa_des(dau_vao, khoa_64, in_trang_thai);
        tach_khoi_thanh_8byte(c_i, &ban_ma[k * DES_BLOCK_SIZE]);
        khoi_truoc = c_i;

        if (in_trang_thai) {
            printf("  => Khoi ma c_%zu     : %016llX\n\n", k + 1, (unsigned long long)c_i);
        }
    }

    free(bo_dem);
    return do_dai_dem;
}

size_t des_cbc_decrypt(const uint8_t *ban_ma, size_t do_dai_ma,
                       uint64_t khoa_64, uint64_t iv,
                       uint8_t *ban_ro, int in_trang_thai) {
    if (do_dai_ma == 0 || do_dai_ma % DES_BLOCK_SIZE != 0) return 0;

    size_t so_khoi = do_dai_ma / DES_BLOCK_SIZE;
    uint8_t *bo_dem = (uint8_t *)malloc(do_dai_ma);
    if (!bo_dem) return 0;

    if (in_trang_thai) {
        printf(">>> [BAT DAU GIAI MA DES-CBC] <<<\n");
        printf("Do dai ban ma : %zu byte (%zu khoi) | IV (c_0): %016llX\n\n",
               do_dai_ma, so_khoi, (unsigned long long)iv);
    }

    uint64_t khoi_truoc = iv;
    for (size_t k = 0; k < so_khoi; k++) {
        uint64_t c_i = ghep_8byte_thanh_khoi(&ban_ma[k * DES_BLOCK_SIZE]);

        if (in_trang_thai) {
            printf("========================================================================\n");
            printf("[DES-CBC DEC | Khoi %zu/%zu]\n", k + 1, so_khoi);
            printf("  Khoi ma c_%zu        : %016llX\n", k + 1, (unsigned long long)c_i);
            printf("  Vector c_%zu         : %016llX\n", k, (unsigned long long)khoi_truoc);
        }

        uint64_t giai_loi = giai_ma_des(c_i, khoa_64, in_trang_thai);
        uint64_t m_i = giai_loi ^ khoi_truoc;
        tach_khoi_thanh_8byte(m_i, &bo_dem[k * DES_BLOCK_SIZE]);
        khoi_truoc = c_i;

        if (in_trang_thai) {
            printf("  D_k(c_%zu)           : %016llX\n", k + 1, (unsigned long long)giai_loi);
            printf("  => Ban ro m_%zu      : %016llX\n\n", k + 1, (unsigned long long)m_i);
        }
    }

    size_t do_dai_goc = des_pkcs5_unpad(bo_dem, do_dai_ma);
    if (do_dai_goc > 0) {
        memcpy(ban_ro, bo_dem, do_dai_goc);
        ban_ro[do_dai_goc] = '\0';
        if (in_trang_thai) {
            printf("Go dem PKCS#5: Bo %zu byte dem (0x%02X) => Con lai %zu byte goc.\n\n",
                   do_dai_ma - do_dai_goc, bo_dem[do_dai_ma - 1], do_dai_goc);
        }
    }

    free(bo_dem);
    return do_dai_goc;
}

size_t des_ctr_encrypt(const uint8_t *ban_ro, size_t do_dai_ro,
                       uint64_t khoa_64, uint64_t iv_counter,
                       uint8_t *ban_ma, int in_trang_thai) {
    uint64_t counter = iv_counter;
    size_t da_xu_ly = 0, khoi_idx = 0;

    if (in_trang_thai) {
        printf(">>> [BAT DAU MA HOA DES-CTR (KHONG CAN DEM)] <<<\n");
        printf("Do dai goc : %zu byte | Counter khoi dau: %016llX\n\n",
               do_dai_ro, (unsigned long long)iv_counter);
    }

    while (da_xu_ly < do_dai_ro) {
        size_t con_lai = do_dai_ro - da_xu_ly;
        size_t so_byte = (con_lai < DES_BLOCK_SIZE) ? con_lai : DES_BLOCK_SIZE;

        if (in_trang_thai) {
            printf("========================================================================\n");
            printf("[DES-CTR ENC | Khoi %zu (%zu byte)]\n", khoi_idx + 1, so_byte);
            printf("  Counter_%zu          : %016llX\n", khoi_idx + 1, (unsigned long long)counter);
            printf("  Ban ro m_%zu         : ", khoi_idx + 1);
            in_mang_byte_hex(&ban_ro[da_xu_ly], so_byte);
            printf("\n");
        }

        uint64_t dong_khoa = ma_hoa_des(counter, khoa_64, in_trang_thai);
        uint8_t byte_khoa[8];
        tach_khoi_thanh_8byte(dong_khoa, byte_khoa);

        for (size_t i = 0; i < so_byte; i++) {
            ban_ma[da_xu_ly + i] = ban_ro[da_xu_ly + i] ^ byte_khoa[i];
        }

        if (in_trang_thai) {
            printf("  Keystream E_k(Ctr) : %016llX\n", (unsigned long long)dong_khoa);
            printf("  => Ban ma c_%zu      : ", khoi_idx + 1);
            in_mang_byte_hex(&ban_ma[da_xu_ly], so_byte);
            printf("\n\n");
        }

        counter++;
        da_xu_ly += so_byte;
        khoi_idx++;
    }
    return do_dai_ro;
}

size_t des_ctr_decrypt(const uint8_t *ban_ma, size_t do_dai_ma,
                       uint64_t khoa_64, uint64_t iv_counter,
                       uint8_t *ban_ro, int in_trang_thai) {
    uint64_t counter = iv_counter;
    size_t da_xu_ly = 0, khoi_idx = 0;

    if (in_trang_thai) {
        printf(">>> [BAT DAU GIAI MA DES-CTR (DUNG LAI HAM MA HOA E_k)] <<<\n");
        printf("Do dai ma  : %zu byte | Counter khoi dau: %016llX\n\n",
               do_dai_ma, (unsigned long long)iv_counter);
    }

    while (da_xu_ly < do_dai_ma) {
        size_t con_lai = do_dai_ma - da_xu_ly;
        size_t so_byte = (con_lai < DES_BLOCK_SIZE) ? con_lai : DES_BLOCK_SIZE;

        if (in_trang_thai) {
            printf("========================================================================\n");
            printf("[DES-CTR DEC | Khoi %zu (%zu byte)]\n", khoi_idx + 1, so_byte);
            printf("  Counter_%zu          : %016llX\n", khoi_idx + 1, (unsigned long long)counter);
            printf("  Ban ma c_%zu         : ", khoi_idx + 1);
            in_mang_byte_hex(&ban_ma[da_xu_ly], so_byte);
            printf("\n");
        }

        uint64_t dong_khoa = ma_hoa_des(counter, khoa_64, in_trang_thai);
        uint8_t byte_khoa[8];
        tach_khoi_thanh_8byte(dong_khoa, byte_khoa);

        for (size_t i = 0; i < so_byte; i++) {
            ban_ro[da_xu_ly + i] = ban_ma[da_xu_ly + i] ^ byte_khoa[i];
        }

        if (in_trang_thai) {
            printf("  Keystream E_k(Ctr) : %016llX\n", (unsigned long long)dong_khoa);
            printf("  => Ban ro m_%zu      : ", khoi_idx + 1);
            in_mang_byte_hex(&ban_ro[da_xu_ly], so_byte);
            printf("\n\n");
        }

        counter++;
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
    uint64_t ban_ro_mau = 0x0000000000000003ULL;
    uint64_t khoa       = 0x133457799BBCDFF1ULL;
    uint64_t iv         = 0x1122334455667788ULL;
    uint64_t counter0   = 0x1122334455667700ULL;

    printf("########################################################################\n");
    printf("# PHAN 1: KIEM DINH 1 KHOI 64-BIT DES (CHI TIET 16 VONG MA & GIAI MA)  #\n");
    printf("########################################################################\n");
    uint64_t ban_ma_1khoi = ma_hoa_des(ban_ro_mau, khoa, 1);
    uint64_t giai_ma_1khoi = giai_ma_des(ban_ma_1khoi, khoa, 1);

    printf(">>> TONG KET KIEM DINH 1 KHOI DES <<<\n");
    printf("Ban ro dau vao      : %016llX\n", (unsigned long long)ban_ro_mau);
    printf("Khoa 64-bit         : %016llX\n", (unsigned long long)khoa);
    printf("Ban ma tinh duoc    : %016llX\n", (unsigned long long)ban_ma_1khoi);
    printf("Ban giai ma         : %016llX\n", (unsigned long long)giai_ma_1khoi);
    printf("Kiem tra giai ma    : %s\n\n",
           (giai_ma_1khoi == ban_ro_mau) ? "PASS - KHOP BAN RO GOC" : "FAIL");

    const char *van_ban = "Bai tap lon Mat ma va An toan mang - Nhom 5 - Hoang Gia Bao!";
    size_t len = strlen(van_ban);
    uint8_t ma_cbc[256], giai_cbc[256];
    uint8_t ma_ctr[256], giai_ctr[256];

    printf("########################################################################\n");
    printf("# PHAN 2: KIEM DINH DES CHE DO CBC & CTR VOI CHUOI TEXT BAT KY (%zu B) #\n", len);
    printf("########################################################################\n");
    printf("Chuoi goc : \"%s\"\n\n", van_ban);

    size_t len_ma_cbc = des_cbc_encrypt((const uint8_t *)van_ban, len, khoa, iv, ma_cbc, 1);
    printf("Chuoi ban ma DES-CBC (%zu byte Hex): ", len_ma_cbc);
    in_mang_byte_hex(ma_cbc, len_ma_cbc);
    printf("\n\n");

    size_t len_gm_cbc = des_cbc_decrypt(ma_cbc, len_ma_cbc, khoa, iv, giai_cbc, 1);
    printf(">>> TONG KET DES-CBC: \"%s\" (%zuB -> %zuB ma -> %zuB giai) [%s]\n\n",
           giai_cbc, len, len_ma_cbc, len_gm_cbc,
           (len_gm_cbc == len && memcmp(van_ban, giai_cbc, len) == 0) ? "PASS" : "FAIL");

    size_t len_ma_ctr = des_ctr_encrypt((const uint8_t *)van_ban, len, khoa, counter0, ma_ctr, 1);
    printf("Chuoi ban ma DES-CTR (%zu byte Hex): ", len_ma_ctr);
    in_mang_byte_hex(ma_ctr, len_ma_ctr);
    printf("\n\n");

    size_t len_gm_ctr = des_ctr_decrypt(ma_ctr, len_ma_ctr, khoa, counter0, giai_ctr, 1);
    printf(">>> TONG KET DES-CTR: \"%s\" (%zuB -> %zuB ma -> %zuB giai) [%s]\n",
           giai_ctr, len, len_ma_ctr, len_gm_ctr,
           (len_gm_ctr == len && memcmp(van_ban, giai_ctr, len) == 0) ? "PASS" : "FAIL");

    return 0;
}