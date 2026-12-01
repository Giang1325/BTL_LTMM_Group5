#include "tien_ich.h"

int do_dai_chuoi(const char *chuoi) {
    int dem = 0;
    while (chuoi[dem] != '\0') {
        dem++;
    }
    return dem;
}

void sao_chep_mang(unsigned char *dich, const unsigned char *nguon, int so_luong) {
    int chi_so;
    for (chi_so = 0; chi_so < so_luong; chi_so++) {
        dich[chi_so] = nguon[chi_so];
    }
}

void dat_gia_tri_mang(unsigned char *mang, unsigned char gia_tri, int so_luong) {
    int chi_so;
    for (chi_so = 0; chi_so < so_luong; chi_so++) {
        mang[chi_so] = gia_tri;
    }
}

int so_sanh_mang(const unsigned char *mang_mot, const unsigned char *mang_hai, int so_luong) {
    int chi_so;
    for (chi_so = 0; chi_so < so_luong; chi_so++) {
        if (mang_mot[chi_so] != mang_hai[chi_so]) {
            return 0;
        }
    }
    return 1;
}

void phep_xor_mang(unsigned char *ket_qua, const unsigned char *mang_mot, const unsigned char *mang_hai, int so_luong) {
    int chi_so;
    for (chi_so = 0; chi_so < so_luong; chi_so++) {
        ket_qua[chi_so] = mang_mot[chi_so] ^ mang_hai[chi_so];
    }
}

void in_mang_hex(const char *nhan, const unsigned char *du_lieu, int so_luong) {
    int chi_so;
    printf("%s", nhan);
    for (chi_so = 0; chi_so < so_luong; chi_so++) {
        printf("%02X ", du_lieu[chi_so]);
    }
    printf("\n");
}

void tang_bo_dem(unsigned char *bo_dem, int kich_thuoc_khoi) {
    int chi_so;
    for (chi_so = kich_thuoc_khoi - 1; chi_so >= 0; chi_so--) {
        bo_dem[chi_so]++;
        if (bo_dem[chi_so] != 0) {
            break;
        }
    }
}

int dem_pkcs7(const unsigned char *du_lieu_vao, int do_dai_vao, unsigned char *du_lieu_ra, int kich_thuoc_khoi) {
    int so_khoi = (int)ceil((double)(do_dai_vao + 1) / (double)kich_thuoc_khoi);
    int tong_do_dai = so_khoi * kich_thuoc_khoi;
    int so_byte_dem = tong_do_dai - do_dai_vao;
    int chi_so;

    sao_chep_mang(du_lieu_ra, du_lieu_vao, do_dai_vao);
    for (chi_so = do_dai_vao; chi_so < tong_do_dai; chi_so++) {
        du_lieu_ra[chi_so] = (unsigned char)so_byte_dem;
    }
    return tong_do_dai;
}

int bo_dem_pkcs7(const unsigned char *du_lieu_vao, int do_dai_vao, unsigned char *du_lieu_ra, int kich_thuoc_khoi) {
    int gia_tri_dem;
    int chi_so;
    int do_dai_goc;

    if (do_dai_vao <= 0 || (do_dai_vao % kich_thuoc_khoi) != 0) {
        return -1;
    }
    gia_tri_dem = (int)du_lieu_vao[do_dai_vao - 1];
    if (gia_tri_dem <= 0 || gia_tri_dem > kich_thuoc_khoi) {
        return -1;
    }
    for (chi_so = do_dai_vao - gia_tri_dem; chi_so < do_dai_vao; chi_so++) {
        if ((int)du_lieu_vao[chi_so] != gia_tri_dem) {
            return -1;
        }
    }
    do_dai_goc = do_dai_vao - gia_tri_dem;
    sao_chep_mang(du_lieu_ra, du_lieu_vao, do_dai_goc);
    du_lieu_ra[do_dai_goc] = '\0';
    return do_dai_goc;
}
