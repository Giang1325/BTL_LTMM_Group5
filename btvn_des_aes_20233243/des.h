#ifndef DES_H
#define DES_H

#include "tien_ich.h"

#define KICH_THUOC_KHOI_DES 8
#define SO_VONG_DES 16

void des_ma_hoa_khoi(const unsigned char ban_ro[8], const unsigned char khoa[8], unsigned char ban_ma[8], int in_chi_tiet);
void des_giai_ma_khoi(const unsigned char ban_ma[8], const unsigned char khoa[8], unsigned char ban_ro[8], int in_chi_tiet);

int des_ma_hoa_cbc(const unsigned char *ban_ro, int do_dai_vao, const unsigned char khoa[8], const unsigned char vector_khoi_tao[8], unsigned char *ban_ma);
int des_giai_ma_cbc(const unsigned char *ban_ma, int do_dai_vao, const unsigned char khoa[8], const unsigned char vector_khoi_tao[8], unsigned char *ban_ro);

int des_ma_hoa_ctr(const unsigned char *ban_ro, int do_dai_vao, const unsigned char khoa[8], const unsigned char vector_khoi_tao[8], unsigned char *ban_ma);
int des_giai_ma_ctr(const unsigned char *ban_ma, int do_dai_vao, const unsigned char khoa[8], const unsigned char vector_khoi_tao[8], unsigned char *ban_ro);

#endif
