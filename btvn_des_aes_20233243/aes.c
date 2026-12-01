#include "aes.h"

static const unsigned char HOP_S_AES[256] = {
    0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5, 0x30, 0x01, 0x67, 0x2b, 0xfe, 0xd7, 0xab, 0x76,
    0xca, 0x82, 0xc9, 0x7d, 0xfa, 0x59, 0x47, 0xf0, 0xad, 0xd4, 0xa2, 0xaf, 0x9c, 0xa4, 0x72, 0xc0,
    0xb7, 0xfd, 0x93, 0x26, 0x36, 0x3f, 0xf7, 0xcc, 0x34, 0xa5, 0xe5, 0xf1, 0x71, 0xd8, 0x31, 0x15,
    0x04, 0xc7, 0x23, 0xc3, 0x18, 0x96, 0x05, 0x9a, 0x07, 0x12, 0x80, 0xe2, 0xeb, 0x27, 0xb2, 0x75,
    0x09, 0x83, 0x2c, 0x1a, 0x1b, 0x6e, 0x5a, 0xa0, 0x52, 0x3b, 0xd6, 0xb3, 0x29, 0xe3, 0x2f, 0x84,
    0x53, 0xd1, 0x00, 0xed, 0x20, 0xfc, 0xb1, 0x5b, 0x6a, 0xcb, 0xbe, 0x39, 0x4a, 0x4c, 0x58, 0xcf,
    0xd0, 0xef, 0xaa, 0xfb, 0x43, 0x4d, 0x33, 0x85, 0x45, 0xf9, 0x02, 0x7f, 0x50, 0x3c, 0x9f, 0xa8,
    0x51, 0xa3, 0x40, 0x8f, 0x92, 0x9d, 0x38, 0xf5, 0xbc, 0xb6, 0xda, 0x21, 0x10, 0xff, 0xf3, 0xd2,
    0xcd, 0x0c, 0x13, 0xec, 0x5f, 0x97, 0x44, 0x17, 0xc4, 0xa7, 0x7e, 0x3d, 0x64, 0x5d, 0x19, 0x73,
    0x60, 0x81, 0x4f, 0xdc, 0x22, 0x2a, 0x90, 0x88, 0x46, 0xee, 0xb8, 0x14, 0xde, 0x5e, 0x0b, 0xdb,
    0xe0, 0x32, 0x3a, 0x0a, 0x49, 0x06, 0x24, 0x5c, 0xc2, 0xd3, 0xac, 0x62, 0x91, 0x95, 0xe4, 0x79,
    0xe7, 0xc8, 0x37, 0x6d, 0x8d, 0xd5, 0x4e, 0xa9, 0x6c, 0x56, 0xf4, 0xea, 0x65, 0x7a, 0xae, 0x08,
    0xba, 0x78, 0x25, 0x2e, 0x1c, 0xa6, 0xb4, 0xc6, 0xe8, 0xdd, 0x74, 0x1f, 0x4b, 0xbd, 0x8b, 0x8a,
    0x70, 0x3e, 0xb5, 0x66, 0x48, 0x03, 0xf6, 0x0e, 0x61, 0x35, 0x57, 0xb9, 0x86, 0xc1, 0x1d, 0x9e,
    0xe1, 0xf8, 0x98, 0x11, 0x69, 0xd9, 0x8e, 0x94, 0x9b, 0x1e, 0x87, 0xe9, 0xce, 0x55, 0x28, 0xdf,
    0x8c, 0xa1, 0x89, 0x0d, 0xbf, 0xe6, 0x42, 0x68, 0x41, 0x99, 0x2d, 0x0f, 0xb0, 0x54, 0xbb, 0x16
};

static const unsigned char HOP_S_AES_NGUOC[256] = {
    0x52, 0x09, 0x6a, 0xd5, 0x30, 0x36, 0xa5, 0x38, 0xbf, 0x40, 0xa3, 0x9e, 0x81, 0xf3, 0xd7, 0xfb,
    0x7c, 0xe3, 0x39, 0x82, 0x9b, 0x2f, 0xff, 0x87, 0x34, 0x8e, 0x43, 0x44, 0xc4, 0xde, 0xe9, 0xcb,
    0x54, 0x7b, 0x94, 0x32, 0xa6, 0xc2, 0x23, 0x3d, 0xee, 0x4c, 0x95, 0x0b, 0x42, 0xfa, 0xc3, 0x4e,
    0x08, 0x2e, 0xa1, 0x66, 0x28, 0xd9, 0x24, 0xb2, 0x76, 0x5b, 0xa2, 0x49, 0x6d, 0x8b, 0xd1, 0x25,
    0x72, 0xf8, 0xf6, 0x64, 0x86, 0x68, 0x98, 0x16, 0xd4, 0xa4, 0x5c, 0xcc, 0x5d, 0x65, 0xb6, 0x92,
    0x6c, 0x70, 0x48, 0x50, 0xfd, 0xed, 0xb9, 0xda, 0x5e, 0x15, 0x46, 0x57, 0xa7, 0x8d, 0x9d, 0x84,
    0x90, 0xd8, 0xab, 0x00, 0x8c, 0xbc, 0xd3, 0x0a, 0xf7, 0xe4, 0x58, 0x05, 0xb8, 0xb3, 0x45, 0x06,
    0xd0, 0x2c, 0x1e, 0x8f, 0xca, 0x3f, 0x0f, 0x02, 0xc1, 0xaf, 0xbd, 0x03, 0x01, 0x13, 0x8a, 0x6b,
    0x3a, 0x91, 0x11, 0x41, 0x4f, 0x67, 0xdc, 0xea, 0x97, 0xf2, 0xcf, 0xce, 0xf0, 0xb4, 0xe6, 0x73,
    0x96, 0xac, 0x74, 0x22, 0xe7, 0xad, 0x35, 0x85, 0xe2, 0xf9, 0x37, 0xe8, 0x1c, 0x75, 0xdf, 0x6e,
    0x47, 0xf1, 0x1a, 0x71, 0x1d, 0x29, 0xc5, 0x89, 0x6f, 0xb7, 0x62, 0x0e, 0xaa, 0x18, 0xbe, 0x1b,
    0xfc, 0x56, 0x3e, 0x4b, 0xc6, 0xd2, 0x79, 0x20, 0x9a, 0xdb, 0xc0, 0xfe, 0x78, 0xcd, 0x5a, 0xf4,
    0x1f, 0xdd, 0xa8, 0x33, 0x88, 0x07, 0xc7, 0x31, 0xb1, 0x12, 0x10, 0x59, 0x27, 0x80, 0xec, 0x5f,
    0x60, 0x51, 0x7f, 0xa9, 0x19, 0xb5, 0x4a, 0x0d, 0x2d, 0xe5, 0x7a, 0x9f, 0x93, 0xc9, 0x9c, 0xef,
    0xa0, 0xe0, 0x3b, 0x4d, 0xae, 0x2a, 0xf5, 0xb0, 0xc8, 0xeb, 0xbb, 0x3c, 0x83, 0x53, 0x99, 0x61,
    0x17, 0x2b, 0x04, 0x7e, 0xba, 0x77, 0xd6, 0x26, 0xe1, 0x69, 0x14, 0x63, 0x55, 0x21, 0x0c, 0x7d
};

static const unsigned char HANG_SO_VONG[11] = {
    0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1b, 0x36
};

static unsigned char nhan_gf(unsigned char so_a, unsigned char so_b) {
    unsigned char ket_qua = 0;
    unsigned char bit_cao;
    int chi_so;
    for (chi_so = 0; chi_so < 8; chi_so++) {
        if ((so_b & 1) != 0) {
            ket_qua ^= so_a;
        }
        bit_cao = (unsigned char)(so_a & 0x80);
        so_a <<= 1;
        if (bit_cao != 0) {
            so_a ^= 0x1b;
        }
        so_b >>= 1;
    }
    return ket_qua;
}

static void xoay_tu(unsigned char tu[4]) {
    unsigned char tam = tu[0];
    tu[0] = tu[1];
    tu[1] = tu[2];
    tu[2] = tu[3];
    tu[3] = tam;
}

static void thay_the_tu(unsigned char tu[4]) {
    int chi_so;
    for (chi_so = 0; chi_so < 4; chi_so++) {
        tu[chi_so] = HOP_S_AES[tu[chi_so]];
    }
}

static void mo_rong_khoa_aes(const unsigned char khoa[16], unsigned char danh_sach_khoa[11][16], int in_chi_tiet) {
    unsigned char tu_khoa[44][4];
    unsigned char tu_tam[4];
    int chi_so, vong, cot, hang;

    for (chi_so = 0; chi_so < 4; chi_so++) {
        tu_khoa[chi_so][0] = khoa[4 * chi_so];
        tu_khoa[chi_so][1] = khoa[4 * chi_so + 1];
        tu_khoa[chi_so][2] = khoa[4 * chi_so + 2];
        tu_khoa[chi_so][3] = khoa[4 * chi_so + 3];
    }

    for (chi_so = 4; chi_so < 44; chi_so++) {
        sao_chep_mang(tu_tam, tu_khoa[chi_so - 1], 4);
        if ((chi_so % 4) == 0) {
            xoay_tu(tu_tam);
            thay_the_tu(tu_tam);
            tu_tam[0] ^= HANG_SO_VONG[chi_so / 4];
        }
        phep_xor_mang(tu_khoa[chi_so], tu_khoa[chi_so - 4], tu_tam, 4);
    }

    for (vong = 0; vong <= 10; vong++) {
        for (cot = 0; cot < 4; cot++) {
            for (hang = 0; hang < 4; hang++) {
                danh_sach_khoa[vong][cot * 4 + hang] = tu_khoa[vong * 4 + cot][hang];
            }
        }
        if (in_chi_tiet) {
            printf("  [AES] Khoa vong K%02d (w[%02d..%02d]): ", vong, vong * 4, vong * 4 + 3);
            in_mang_hex("", danh_sach_khoa[vong], 16);
        }
    }
}

static void in_ma_tran_trang_thai(const char *tieu_de, const unsigned char trang_thai[4][4]) {
    int hang, cot;
    printf("%s\n", tieu_de);
    for (hang = 0; hang < 4; hang++) {
        printf("        ");
        for (cot = 0; cot < 4; cot++) {
            printf("%02X ", trang_thai[hang][cot]);
        }
        printf("\n");
    }
}

static void cong_khoa_vong(unsigned char trang_thai[4][4], const unsigned char khoa_vong[16]) {
    int hang, cot;
    for (cot = 0; cot < 4; cot++) {
        for (hang = 0; hang < 4; hang++) {
            trang_thai[hang][cot] ^= khoa_vong[cot * 4 + hang];
        }
    }
}

static void thay_the_byte(unsigned char trang_thai[4][4]) {
    int hang, cot;
    for (hang = 0; hang < 4; hang++) {
        for (cot = 0; cot < 4; cot++) {
            trang_thai[hang][cot] = HOP_S_AES[trang_thai[hang][cot]];
        }
    }
}

static void thay_the_byte_nguoc(unsigned char trang_thai[4][4]) {
    int hang, cot;
    for (hang = 0; hang < 4; hang++) {
        for (cot = 0; cot < 4; cot++) {
            trang_thai[hang][cot] = HOP_S_AES_NGUOC[trang_thai[hang][cot]];
        }
    }
}

static void dich_hang(unsigned char trang_thai[4][4]) {
    unsigned char tam[4];
    int hang, cot;
    for (hang = 1; hang < 4; hang++) {
        for (cot = 0; cot < 4; cot++) {
            tam[cot] = trang_thai[hang][(cot + hang) % 4];
        }
        for (cot = 0; cot < 4; cot++) {
            trang_thai[hang][cot] = tam[cot];
        }
    }
}

static void dich_hang_nguoc(unsigned char trang_thai[4][4]) {
    unsigned char tam[4];
    int hang, cot;
    for (hang = 1; hang < 4; hang++) {
        for (cot = 0; cot < 4; cot++) {
            tam[(cot + hang) % 4] = trang_thai[hang][cot];
        }
        for (cot = 0; cot < 4; cot++) {
            trang_thai[hang][cot] = tam[cot];
        }
    }
}

static void tron_cot(unsigned char trang_thai[4][4]) {
    unsigned char cot_tam[4];
    int cot;
    for (cot = 0; cot < 4; cot++) {
        cot_tam[0] = trang_thai[0][cot];
        cot_tam[1] = trang_thai[1][cot];
        cot_tam[2] = trang_thai[2][cot];
        cot_tam[3] = trang_thai[3][cot];

        trang_thai[0][cot] = nhan_gf(0x02, cot_tam[0]) ^ nhan_gf(0x03, cot_tam[1]) ^ cot_tam[2] ^ cot_tam[3];
        trang_thai[1][cot] = cot_tam[0] ^ nhan_gf(0x02, cot_tam[1]) ^ nhan_gf(0x03, cot_tam[2]) ^ cot_tam[3];
        trang_thai[2][cot] = cot_tam[0] ^ cot_tam[1] ^ nhan_gf(0x02, cot_tam[2]) ^ nhan_gf(0x03, cot_tam[3]);
        trang_thai[3][cot] = nhan_gf(0x03, cot_tam[0]) ^ cot_tam[1] ^ cot_tam[2] ^ nhan_gf(0x02, cot_tam[3]);
    }
}

static void tron_cot_nguoc(unsigned char trang_thai[4][4]) {
    unsigned char cot_tam[4];
    int cot;
    for (cot = 0; cot < 4; cot++) {
        cot_tam[0] = trang_thai[0][cot];
        cot_tam[1] = trang_thai[1][cot];
        cot_tam[2] = trang_thai[2][cot];
        cot_tam[3] = trang_thai[3][cot];

        trang_thai[0][cot] = nhan_gf(0x0e, cot_tam[0]) ^ nhan_gf(0x0b, cot_tam[1]) ^ nhan_gf(0x0d, cot_tam[2]) ^ nhan_gf(0x09, cot_tam[3]);
        trang_thai[1][cot] = nhan_gf(0x09, cot_tam[0]) ^ nhan_gf(0x0e, cot_tam[1]) ^ nhan_gf(0x0b, cot_tam[2]) ^ nhan_gf(0x0d, cot_tam[3]);
        trang_thai[2][cot] = nhan_gf(0x0d, cot_tam[0]) ^ nhan_gf(0x09, cot_tam[1]) ^ nhan_gf(0x0e, cot_tam[2]) ^ nhan_gf(0x0b, cot_tam[3]);
        trang_thai[3][cot] = nhan_gf(0x0b, cot_tam[0]) ^ nhan_gf(0x0d, cot_tam[1]) ^ nhan_gf(0x09, cot_tam[2]) ^ nhan_gf(0x0e, cot_tam[3]);
    }
}

void aes_ma_hoa_khoi(const unsigned char ban_ro[16], const unsigned char khoa[16], unsigned char ban_ma[16], int in_chi_tiet) {
    unsigned char danh_sach_khoa[11][16];
    unsigned char trang_thai[4][4];
    int hang, cot, vong;

    mo_rong_khoa_aes(khoa, danh_sach_khoa, in_chi_tiet);

    for (cot = 0; cot < 4; cot++) {
        for (hang = 0; hang < 4; hang++) {
            trang_thai[hang][cot] = ban_ro[cot * 4 + hang];
        }
    }

    if (in_chi_tiet) {
        in_ma_tran_trang_thai("  [AES] Trang thai ban dau (Input):", trang_thai);
    }

    cong_khoa_vong(trang_thai, danh_sach_khoa[0]);
    if (in_chi_tiet) {
        in_ma_tran_trang_thai("  [AES] Vong 0 - Sau Cong Khoa Vong (AddRoundKey):", trang_thai);
    }

    for (vong = 1; vong <= 10; vong++) {
        thay_the_byte(trang_thai);
        if (in_chi_tiet) {
            printf("  [AES] Vong %2d - Sau Thay The Byte (SubBytes):", vong);
            in_ma_tran_trang_thai("", trang_thai);
        }

        dich_hang(trang_thai);
        if (in_chi_tiet) {
            printf("  [AES] Vong %2d - Sau Dich Hang (ShiftRows):", vong);
            in_ma_tran_trang_thai("", trang_thai);
        }

        if (vong < 10) {
            tron_cot(trang_thai);
            if (in_chi_tiet) {
                printf("  [AES] Vong %2d - Sau Tron Cot (MixColumns):", vong);
                in_ma_tran_trang_thai("", trang_thai);
            }
        }

        cong_khoa_vong(trang_thai, danh_sach_khoa[vong]);
        if (in_chi_tiet) {
            printf("  [AES] Vong %2d - Sau Cong Khoa Vong (AddRoundKey):", vong);
            in_ma_tran_trang_thai("", trang_thai);
        }
    }

    for (cot = 0; cot < 4; cot++) {
        for (hang = 0; hang < 4; hang++) {
            ban_ma[cot * 4 + hang] = trang_thai[hang][cot];
        }
    }
}

void aes_giai_ma_khoi(const unsigned char ban_ma[16], const unsigned char khoa[16], unsigned char ban_ro[16], int in_chi_tiet) {
    unsigned char danh_sach_khoa[11][16];
    unsigned char trang_thai[4][4];
    int hang, cot, vong;

    mo_rong_khoa_aes(khoa, danh_sach_khoa, 0);

    for (cot = 0; cot < 4; cot++) {
        for (hang = 0; hang < 4; hang++) {
            trang_thai[hang][cot] = ban_ma[cot * 4 + hang];
        }
    }

    cong_khoa_vong(trang_thai, danh_sach_khoa[10]);

    for (vong = 9; vong >= 1; vong--) {
        dich_hang_nguoc(trang_thai);
        thay_the_byte_nguoc(trang_thai);
        cong_khoa_vong(trang_thai, danh_sach_khoa[vong]);
        tron_cot_nguoc(trang_thai);
        if (in_chi_tiet) {
            printf("  [AES Giai Ma] Het vong %2d:", vong);
            in_ma_tran_trang_thai("", trang_thai);
        }
    }

    dich_hang_nguoc(trang_thai);
    thay_the_byte_nguoc(trang_thai);
    cong_khoa_vong(trang_thai, danh_sach_khoa[0]);

    for (cot = 0; cot < 4; cot++) {
        for (hang = 0; hang < 4; hang++) {
            ban_ro[cot * 4 + hang] = trang_thai[hang][cot];
        }
    }
}

int aes_ma_hoa_cbc(const unsigned char *ban_ro, int do_dai_vao, const unsigned char khoa[16], const unsigned char vector_khoi_tao[16], unsigned char *ban_ma) {
    unsigned char vung_dem[1024];
    unsigned char khoi_truoc[16];
    unsigned char khoi_tam[16];
    int do_dai_dem = dem_pkcs7(ban_ro, do_dai_vao, vung_dem, KICH_THUOC_KHOI_AES);
    int vi_tri;

    sao_chep_mang(khoi_truoc, vector_khoi_tao, 16);
    for (vi_tri = 0; vi_tri < do_dai_dem; vi_tri += 16) {
        phep_xor_mang(khoi_tam, vung_dem + vi_tri, khoi_truoc, 16);
        aes_ma_hoa_khoi(khoi_tam, khoa, ban_ma + vi_tri, 0);
        sao_chep_mang(khoi_truoc, ban_ma + vi_tri, 16);
    }
    return do_dai_dem;
}

int aes_giai_ma_cbc(const unsigned char *ban_ma, int do_dai_vao, const unsigned char khoa[16], const unsigned char vector_khoi_tao[16], unsigned char *ban_ro) {
    unsigned char vung_dem[1024];
    unsigned char khoi_truoc[16];
    unsigned char khoi_tam[16];
    int vi_tri;

    if (do_dai_vao <= 0 || (do_dai_vao % 16) != 0) {
        return -1;
    }
    sao_chep_mang(khoi_truoc, vector_khoi_tao, 16);
    for (vi_tri = 0; vi_tri < do_dai_vao; vi_tri += 16) {
        aes_giai_ma_khoi(ban_ma + vi_tri, khoa, khoi_tam, 0);
        phep_xor_mang(vung_dem + vi_tri, khoi_tam, khoi_truoc, 16);
        sao_chep_mang(khoi_truoc, ban_ma + vi_tri, 16);
    }
    return bo_dem_pkcs7(vung_dem, do_dai_vao, ban_ro, KICH_THUOC_KHOI_AES);
}

int aes_ma_hoa_ctr(const unsigned char *ban_ro, int do_dai_vao, const unsigned char khoa[16], const unsigned char vector_khoi_tao[16], unsigned char *ban_ma) {
    unsigned char bo_dem[16];
    unsigned char dong_khoa[16];
    int vi_tri, so_byte_xu_ly;

    sao_chep_mang(bo_dem, vector_khoi_tao, 16);
    for (vi_tri = 0; vi_tri < do_dai_vao; vi_tri += 16) {
        aes_ma_hoa_khoi(bo_dem, khoa, dong_khoa, 0);
        so_byte_xu_ly = (do_dai_vao - vi_tri < 16) ? (do_dai_vao - vi_tri) : 16;
        phep_xor_mang(ban_ma + vi_tri, ban_ro + vi_tri, dong_khoa, so_byte_xu_ly);
        tang_bo_dem(bo_dem, 16);
    }
    return do_dai_vao;
}

int aes_giai_ma_ctr(const unsigned char *ban_ma, int do_dai_vao, const unsigned char khoa[16], const unsigned char vector_khoi_tao[16], unsigned char *ban_ro) {
    unsigned char bo_dem[16];
    unsigned char dong_khoa[16];
    int vi_tri, so_byte_xu_ly;

    sao_chep_mang(bo_dem, vector_khoi_tao, 16);
    for (vi_tri = 0; vi_tri < do_dai_vao; vi_tri += 16) {
        aes_ma_hoa_khoi(bo_dem, khoa, dong_khoa, 0);
        so_byte_xu_ly = (do_dai_vao - vi_tri < 16) ? (do_dai_vao - vi_tri) : 16;
        phep_xor_mang(ban_ro + vi_tri, ban_ma + vi_tri, dong_khoa, so_byte_xu_ly);
        tang_bo_dem(bo_dem, 16);
    }
    ban_ro[do_dai_vao] = '\0';
    return do_dai_vao;
}
