#ifndef TIEN_ICH_H
#define TIEN_ICH_H

#include <stdio.h>
#include <math.h>

int do_dai_chuoi(const char *chuoi);
void sao_chep_mang(unsigned char *dich, const unsigned char *nguon, int so_luong);
void dat_gia_tri_mang(unsigned char *mang, unsigned char gia_tri, int so_luong);
int so_sanh_mang(const unsigned char *mang_mot, const unsigned char *mang_hai, int so_luong);
void phep_xor_mang(unsigned char *ket_qua, const unsigned char *mang_mot, const unsigned char *mang_hai, int so_luong);

void in_mang_hex(const char *nhan, const unsigned char *du_lieu, int so_luong);
void tang_bo_dem(unsigned char *bo_dem, int kich_thuoc_khoi);

int dem_pkcs7(const unsigned char *du_lieu_vao, int do_dai_vao, unsigned char *du_lieu_ra, int kich_thuoc_khoi);
int bo_dem_pkcs7(const unsigned char *du_lieu_vao, int do_dai_vao, unsigned char *du_lieu_ra, int kich_thuoc_khoi);

#endif
