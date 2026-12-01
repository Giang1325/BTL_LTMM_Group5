#include "des.h"

static const int BANG_HOAN_VI_DAU[64] = {
    58, 50, 42, 34, 26, 18, 10, 2,
    60, 52, 44, 36, 28, 20, 12, 4,
    62, 54, 46, 38, 30, 22, 14, 6,
    64, 56, 48, 40, 32, 24, 16, 8,
    57, 49, 41, 33, 25, 17, 9,  1,
    59, 51, 43, 35, 27, 19, 11, 3,
    61, 53, 45, 37, 29, 21, 13, 5,
    63, 55, 47, 39, 31, 23, 15, 7
};

static const int BANG_HOAN_VI_CUOI[64] = {
    40, 8, 48, 16, 56, 24, 64, 32,
    39, 7, 47, 15, 55, 23, 63, 31,
    38, 6, 46, 14, 54, 22, 62, 30,
    37, 5, 45, 13, 53, 21, 61, 29,
    36, 4, 44, 12, 52, 20, 60, 28,
    35, 3, 43, 11, 51, 19, 59, 27,
    34, 2, 42, 10, 50, 18, 58, 26,
    33, 1, 41, 9,  49, 17, 57, 25
};

static const int BANG_MO_RONG_E[48] = {
    32, 1,  2,  3,  4,  5,
    4,  5,  6,  7,  8,  9,
    8,  9,  10, 11, 12, 13,
    12, 13, 14, 15, 16, 17,
    16, 17, 18, 19, 20, 21,
    20, 21, 22, 23, 24, 25,
    24, 25, 26, 27, 28, 29,
    28, 29, 30, 31, 32, 1
};

static const int BANG_HOAN_VI_P[32] = {
    16, 7,  20, 21, 29, 12, 28, 17,
    1,  15, 23, 26, 5,  18, 31, 10,
    2,  8,  24, 14, 32, 27, 3,  9,
    19, 13, 30, 6,  22, 11, 4,  25
};

static const int BANG_CHON_KHOA_1[56] = {
    57, 49, 41, 33, 25, 17, 9,
    1,  58, 50, 42, 34, 26, 18,
    10, 2,  59, 51, 43, 35, 27,
    19, 11, 3,  60, 52, 44, 36,
    63, 55, 47, 39, 31, 23, 15,
    7,  62, 54, 46, 38, 30, 22,
    14, 6,  61, 53, 45, 37, 29,
    21, 13, 5,  28, 20, 12, 4
};

static const int BANG_CHON_KHOA_2[48] = {
    14, 17, 11, 24, 1,  5,
    3,  28, 15, 6,  21, 10,
    23, 19, 12, 4,  26, 8,
    16, 7,  27, 20, 13, 2,
    41, 52, 31, 37, 47, 55,
    30, 40, 51, 45, 33, 48,
    44, 49, 39, 56, 34, 53,
    46, 42, 50, 36, 29, 32
};

static const int SO_BIT_DICH_VONG[16] = {
    1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1
};

static const int HOP_S_DES[8][4][16] = {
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

static int lay_bit(const unsigned char *mang, int vi_tri) {
    int chi_so_byte = (vi_tri - 1) / 8;
    int vi_tri_bit = 7 - ((vi_tri - 1) % 8);
    return (mang[chi_so_byte] >> vi_tri_bit) & 1;
}

static void dat_bit(unsigned char *mang, int vi_tri, int gia_tri) {
    int chi_so_byte = (vi_tri - 1) / 8;
    int vi_tri_bit = 7 - ((vi_tri - 1) % 8);
    if (gia_tri) {
        mang[chi_so_byte] |= (unsigned char)(1 << vi_tri_bit);
    } else {
        mang[chi_so_byte] &= (unsigned char)(~(1 << vi_tri_bit));
    }
}

static void hoan_vi_bit(const unsigned char *dau_vao, unsigned char *dau_ra, const int *bang_hoan_vi, int so_bit) {
    int so_byte = (so_bit + 7) / 8;
    int chi_so;
    dat_gia_tri_mang(dau_ra, 0, so_byte);
    for (chi_so = 0; chi_so < so_bit; chi_so++) {
        dat_bit(dau_ra, chi_so + 1, lay_bit(dau_vao, bang_hoan_vi[chi_so]));
    }
}

static void dich_trai_28_bit(unsigned char khoi_28[4], int so_lan_dich) {
    int lan, chi_so, bit_dau;
    for (lan = 0; lan < so_lan_dich; lan++) {
        bit_dau = lay_bit(khoi_28, 1);
        for (chi_so = 1; chi_so < 28; chi_so++) {
            dat_bit(khoi_28, chi_so, lay_bit(khoi_28, chi_so + 1));
        }
        dat_bit(khoi_28, 28, bit_dau);
    }
}

static void tao_khoa_vong_des(const unsigned char khoa_goc[8], unsigned char danh_sach_khoa_vong[16][6]) {
    unsigned char khoa_56[7];
    unsigned char nua_trai[4];
    unsigned char nua_phai[4];
    unsigned char khoa_gop_56[7];
    int vong, chi_so;

    hoan_vi_bit(khoa_goc, khoa_56, BANG_CHON_KHOA_1, 56);
    dat_gia_tri_mang(nua_trai, 0, 4);
    dat_gia_tri_mang(nua_phai, 0, 4);

    for (chi_so = 1; chi_so <= 28; chi_so++) {
        dat_bit(nua_trai, chi_so, lay_bit(khoa_56, chi_so));
        dat_bit(nua_phai, chi_so, lay_bit(khoa_56, chi_so + 28));
    }

    for (vong = 0; vong < 16; vong++) {
        dich_trai_28_bit(nua_trai, SO_BIT_DICH_VONG[vong]);
        dich_trai_28_bit(nua_phai, SO_BIT_DICH_VONG[vong]);

        dat_gia_tri_mang(khoa_gop_56, 0, 7);
        for (chi_so = 1; chi_so <= 28; chi_so++) {
            dat_bit(khoa_gop_56, chi_so, lay_bit(nua_trai, chi_so));
            dat_bit(khoa_gop_56, chi_so + 28, lay_bit(nua_phai, chi_so));
        }
        hoan_vi_bit(khoa_gop_56, danh_sach_khoa_vong[vong], BANG_CHON_KHOA_2, 48);
    }
}

static void ham_f_des(const unsigned char nua_phai[4], const unsigned char khoa_vong[6], unsigned char ket_qua[4]) {
    unsigned char mo_rong_48[6];
    unsigned char dau_ra_sbox[4];
    int hop, hang, cot, gia_tri_s, chi_so_bit;

    hoan_vi_bit(nua_phai, mo_rong_48, BANG_MO_RONG_E, 48);
    phep_xor_mang(mo_rong_48, mo_rong_48, khoa_vong, 6);

    dat_gia_tri_mang(dau_ra_sbox, 0, 4);
    for (hop = 0; hop < 8; hop++) {
        chi_so_bit = hop * 6 + 1;
        hang = (lay_bit(mo_rong_48, chi_so_bit) << 1) | lay_bit(mo_rong_48, chi_so_bit + 5);
        cot = (lay_bit(mo_rong_48, chi_so_bit + 1) << 3) |
              (lay_bit(mo_rong_48, chi_so_bit + 2) << 2) |
              (lay_bit(mo_rong_48, chi_so_bit + 3) << 1) |
              lay_bit(mo_rong_48, chi_so_bit + 4);

        gia_tri_s = HOP_S_DES[hop][hang][cot];
        dat_bit(dau_ra_sbox, hop * 4 + 1, (gia_tri_s >> 3) & 1);
        dat_bit(dau_ra_sbox, hop * 4 + 2, (gia_tri_s >> 2) & 1);
        dat_bit(dau_ra_sbox, hop * 4 + 3, (gia_tri_s >> 1) & 1);
        dat_bit(dau_ra_sbox, hop * 4 + 4, gia_tri_s & 1);
    }

    hoan_vi_bit(dau_ra_sbox, ket_qua, BANG_HOAN_VI_P, 32);
}

static void xu_ly_khoi_des(const unsigned char dau_vao[8], const unsigned char khoa[8], unsigned char dau_ra[8], int la_giai_ma, int in_chi_tiet) {
    unsigned char danh_sach_khoa_vong[16][6];
    unsigned char sau_ip[8];
    unsigned char trai[4], phai[4], trai_moi[4], phai_moi[4], ket_qua_f[4];
    unsigned char truoc_ip_nguoc[8];
    int vong, chi_so_khoa;

    tao_khoa_vong_des(khoa, danh_sach_khoa_vong);
    hoan_vi_bit(dau_vao, sau_ip, BANG_HOAN_VI_DAU, 64);

    sao_chep_mang(trai, sau_ip, 4);
    sao_chep_mang(phai, sau_ip + 4, 4);

    if (in_chi_tiet) {
        in_mang_hex("  [DES] Sau Hoan Vi Khoi Dau (IP): ", sau_ip, 8);
        in_mang_hex("        L0 = ", trai, 4);
        in_mang_hex("        R0 = ", phai, 4);
    }

    for (vong = 0; vong < 16; vong++) {
        chi_so_khoa = la_giai_ma ? (15 - vong) : vong;
        sao_chep_mang(trai_moi, phai, 4);
        ham_f_des(phai, danh_sach_khoa_vong[chi_so_khoa], ket_qua_f);
        phep_xor_mang(phai_moi, trai, ket_qua_f, 4);

        sao_chep_mang(trai, trai_moi, 4);
        sao_chep_mang(phai, phai_moi, 4);

        if (in_chi_tiet) {
            printf("  [DES] Vong %2d | K%02d: ", vong + 1, chi_so_khoa + 1);
            in_mang_hex("", danh_sach_khoa_vong[chi_so_khoa], 6);
            printf("                L%02d: ", vong + 1);
            in_mang_hex("", trai, 4);
            printf("                R%02d: ", vong + 1);
            in_mang_hex("", phai, 4);
        }
    }

    sao_chep_mang(truoc_ip_nguoc, phai, 4);
    sao_chep_mang(truoc_ip_nguoc + 4, trai, 4);
    hoan_vi_bit(truoc_ip_nguoc, dau_ra, BANG_HOAN_VI_CUOI, 64);

    if (in_chi_tiet) {
        in_mang_hex("  [DES] Sau Hoan Vi Nguoc (IP^-1): ", dau_ra, 8);
    }
}

void des_ma_hoa_khoi(const unsigned char ban_ro[8], const unsigned char khoa[8], unsigned char ban_ma[8], int in_chi_tiet) {
    xu_ly_khoi_des(ban_ro, khoa, ban_ma, 0, in_chi_tiet);
}

void des_giai_ma_khoi(const unsigned char ban_ma[8], const unsigned char khoa[8], unsigned char ban_ro[8], int in_chi_tiet) {
    xu_ly_khoi_des(ban_ma, khoa, ban_ro, 1, in_chi_tiet);
}

int des_ma_hoa_cbc(const unsigned char *ban_ro, int do_dai_vao, const unsigned char khoa[8], const unsigned char vector_khoi_tao[8], unsigned char *ban_ma) {
    unsigned char vung_dem[1024];
    unsigned char khoi_truoc[8];
    unsigned char khoi_tam[8];
    int do_dai_dem = dem_pkcs7(ban_ro, do_dai_vao, vung_dem, KICH_THUOC_KHOI_DES);
    int vi_tri;

    sao_chep_mang(khoi_truoc, vector_khoi_tao, 8);
    for (vi_tri = 0; vi_tri < do_dai_dem; vi_tri += 8) {
        phep_xor_mang(khoi_tam, vung_dem + vi_tri, khoi_truoc, 8);
        des_ma_hoa_khoi(khoi_tam, khoa, ban_ma + vi_tri, 0);
        sao_chep_mang(khoi_truoc, ban_ma + vi_tri, 8);
    }
    return do_dai_dem;
}

int des_giai_ma_cbc(const unsigned char *ban_ma, int do_dai_vao, const unsigned char khoa[8], const unsigned char vector_khoi_tao[8], unsigned char *ban_ro) {
    unsigned char vung_dem[1024];
    unsigned char khoi_truoc[8];
    unsigned char khoi_tam[8];
    int vi_tri;

    if (do_dai_vao <= 0 || (do_dai_vao % 8) != 0) {
        return -1;
    }
    sao_chep_mang(khoi_truoc, vector_khoi_tao, 8);
    for (vi_tri = 0; vi_tri < do_dai_vao; vi_tri += 8) {
        des_giai_ma_khoi(ban_ma + vi_tri, khoa, khoi_tam, 0);
        phep_xor_mang(vung_dem + vi_tri, khoi_tam, khoi_truoc, 8);
        sao_chep_mang(khoi_truoc, ban_ma + vi_tri, 8);
    }
    return bo_dem_pkcs7(vung_dem, do_dai_vao, ban_ro, KICH_THUOC_KHOI_DES);
}

int des_ma_hoa_ctr(const unsigned char *ban_ro, int do_dai_vao, const unsigned char khoa[8], const unsigned char vector_khoi_tao[8], unsigned char *ban_ma) {
    unsigned char bo_dem[8];
    unsigned char dong_khoa[8];
    int vi_tri, so_byte_xu_ly;

    sao_chep_mang(bo_dem, vector_khoi_tao, 8);
    for (vi_tri = 0; vi_tri < do_dai_vao; vi_tri += 8) {
        des_ma_hoa_khoi(bo_dem, khoa, dong_khoa, 0);
        so_byte_xu_ly = (do_dai_vao - vi_tri < 8) ? (do_dai_vao - vi_tri) : 8;
        phep_xor_mang(ban_ma + vi_tri, ban_ro + vi_tri, dong_khoa, so_byte_xu_ly);
        tang_bo_dem(bo_dem, 8);
    }
    return do_dai_vao;
}

int des_giai_ma_ctr(const unsigned char *ban_ma, int do_dai_vao, const unsigned char khoa[8], const unsigned char vector_khoi_tao[8], unsigned char *ban_ro) {
    unsigned char bo_dem[8];
    unsigned char dong_khoa[8];
    int vi_tri, so_byte_xu_ly;

    sao_chep_mang(bo_dem, vector_khoi_tao, 8);
    for (vi_tri = 0; vi_tri < do_dai_vao; vi_tri += 8) {
        des_ma_hoa_khoi(bo_dem, khoa, dong_khoa, 0);
        so_byte_xu_ly = (do_dai_vao - vi_tri < 8) ? (do_dai_vao - vi_tri) : 8;
        phep_xor_mang(ban_ro + vi_tri, ban_ma + vi_tri, dong_khoa, so_byte_xu_ly);
        tang_bo_dem(bo_dem, 8);
    }
    ban_ro[do_dai_vao] = '\0';
    return do_dai_vao;
}
