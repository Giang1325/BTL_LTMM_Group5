#ifndef AES_H
#define AES_H

#include "tien_ich.h"

#define KICH_THUOC_KHOI_AES 16
#define SO_VONG_AES 10

void aes_ma_hoa_khoi(const unsigned char ban_ro[16], const unsigned char khoa[16], unsigned char ban_ma[16], int in_chi_tiet);
void aes_giai_ma_khoi(const unsigned char ban_ma[16], const unsigned char khoa[16], unsigned char ban_ro[16], int in_chi_tiet);

int aes_ma_hoa_cbc(const unsigned char *ban_ro, int do_dai_vao, const unsigned char khoa[16], const unsigned char vector_khoi_tao[16], unsigned char *ban_ma);
int aes_giai_ma_cbc(const unsigned char *ban_ma, int do_dai_vao, const unsigned char khoa[16], const unsigned char vector_khoi_tao[16], unsigned char *ban_ro);

int aes_ma_hoa_ctr(const unsigned char *ban_ro, int do_dai_vao, const unsigned char khoa[16], const unsigned char vector_khoi_tao[16], unsigned char *ban_ma);
int aes_giai_ma_ctr(const unsigned char *ban_ma, int do_dai_vao, const unsigned char khoa[16], const unsigned char vector_khoi_tao[16], unsigned char *ban_ro);

#endif
