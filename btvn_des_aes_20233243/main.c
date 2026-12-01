#include "des.h"
#include "aes.h"

static void kiem_tra_test_vector_des(void) {
    unsigned char khoa_mau[8] = {0x13, 0x34, 0x57, 0x79, 0x9B, 0xBC, 0xDF, 0xF1};
    unsigned char ban_ro_mau[8] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF};
    unsigned char ban_ma_chuan[8] = {0x85, 0xE8, 0x13, 0x54, 0x0F, 0x0A, 0xB4, 0x05};
    unsigned char ban_ma_tinh[8];
    unsigned char ban_giai_ma[8];

    printf("1. KIEM DINH THUAT TOAN DES (TEST VECTOR CHUAN TREN BANG)\n");
    in_mang_hex("Khoa DES (K)    : ", khoa_mau, 8);
    in_mang_hex("Ban ro (P)      : ", ban_ro_mau, 8);

    des_ma_hoa_khoi(ban_ro_mau, khoa_mau, ban_ma_tinh, 1);

    in_mang_hex("Ban ma tinh duoc: ", ban_ma_tinh, 8);
    in_mang_hex("Ban ma ky vong  : ", ban_ma_chuan, 8);
    printf("Ket luan ma hoa : %s\n", so_sanh_mang(ban_ma_tinh, ban_ma_chuan, 8) ? "KHOP CHINH XAC" : "SAI LECH");

    des_giai_ma_khoi(ban_ma_tinh, khoa_mau, ban_giai_ma, 0);
    in_mang_hex("Giai ma lai (P'): ", ban_giai_ma, 8);
    printf("Ket luan giai ma: %s\n\n", so_sanh_mang(ban_giai_ma, ban_ro_mau, 8) ? "KHOP CHINH XAC" : "SAI LECH");
}

static void kiem_tra_test_vector_aes(void) {
    /* Vi du 1: Test vector chuan FIPS 197 */
    unsigned char khoa_1[16] = {
        0x2B, 0x7E, 0x15, 0x16, 0x28, 0xAE, 0xD2, 0xA6,
        0xAB, 0xF7, 0x15, 0x88, 0x09, 0xCF, 0x4F, 0x3C
    };
    unsigned char ban_ro_1[16] = {
        0x32, 0x43, 0xF6, 0xA8, 0x88, 0x5A, 0x30, 0x8D,
        0x31, 0x31, 0x98, 0xA2, 0xE0, 0x37, 0x07, 0x34
    };
    unsigned char ban_ma_chuan_1[16] = {
        0x39, 0x25, 0x84, 0x1D, 0x02, 0xDC, 0x09, 0xFB,
        0xDC, 0x11, 0x85, 0x97, 0x19, 0x6A, 0x0B, 0x32
    };

    /* Vi du 2: Test vector tren bang (K = 00..00, P = 00..00 11) */
    unsigned char khoa_2[16] = {0};
    unsigned char ban_ro_2[16] = {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11
    };

    unsigned char ban_ma_tinh[16];
    unsigned char ban_giai_ma[16];

    printf("2. KIEM DINH THUAT TOAN AES-128 (TEST VECTOR CHUAN TREN BANG)\n");
    printf("--- Bo kiem thu A (Chuan giao trinh FIPS 197) ---\n");
    in_mang_hex("Khoa AES (K)    : ", khoa_1, 16);
    in_mang_hex("Ban ro (P)      : ", ban_ro_1, 16);

    aes_ma_hoa_khoi(ban_ro_1, khoa_1, ban_ma_tinh, 1);

    in_mang_hex("Ban ma tinh duoc: ", ban_ma_tinh, 16);
    in_mang_hex("Ban ma ky vong  : ", ban_ma_chuan_1, 16);
    printf("Ket luan ma hoa : %s\n", so_sanh_mang(ban_ma_tinh, ban_ma_chuan_1, 16) ? "KHOP CHINH XAC" : "SAI LECH");

    aes_giai_ma_khoi(ban_ma_tinh, khoa_1, ban_giai_ma, 0);
    in_mang_hex("Giai ma lai (P'): ", ban_giai_ma, 16);
    printf("Ket luan giai ma: %s\n\n", so_sanh_mang(ban_giai_ma, ban_ro_1, 16) ? "KHOP CHINH XAC" : "SAI LECH");

    printf("--- Bo kiem thu B (Test vector tren bang: K = 00..00, P = 00..00 11) ---\n");
    in_mang_hex("Khoa AES (K)    : ", khoa_2, 16);
    in_mang_hex("Ban ro (P)      : ", ban_ro_2, 16);

    aes_ma_hoa_khoi(ban_ro_2, khoa_2, ban_ma_tinh, 1);
    in_mang_hex("Ban ma tinh duoc: ", ban_ma_tinh, 16);

    aes_giai_ma_khoi(ban_ma_tinh, khoa_2, ban_giai_ma, 0);
    in_mang_hex("Giai ma lai (P'): ", ban_giai_ma, 16);
    printf("Ket luan giai ma: %s\n\n", so_sanh_mang(ban_giai_ma, ban_ro_2, 16) ? "KHOP CHINH XAC" : "SAI LECH");
}

static void kiem_tra_che_do_chuoi_bat_ky(void) {
    const char *van_ban_goc = "Sinh vien Dong Vu Ngoc Anh - MSSV 20233243 - Bai tap lon DES va AES-128 che do CBC/CTR!";
    int do_dai_van_ban = do_dai_chuoi(van_ban_goc);

    unsigned char khoa_des[8] = {0x13, 0x34, 0x57, 0x79, 0x9B, 0xBC, 0xDF, 0xF1};
    unsigned char iv_des[8]   = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};

    unsigned char khoa_aes[16] = {
        0x2B, 0x7E, 0x15, 0x16, 0x28, 0xAE, 0xD2, 0xA6,
        0xAB, 0xF7, 0x15, 0x88, 0x09, 0xCF, 0x4F, 0x3C
    };
    unsigned char iv_aes[16] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F
    };

    unsigned char vung_ma[512];
    unsigned char vung_giai_ma[512];
    int do_dai_ma, do_dai_giai;

    printf("3. DONG GOI CHE DO CBC & CTR VOI CHUOI DO DAI BAT KY (%d BYTES)\n", do_dai_van_ban);
    printf("Van ban goc: \"%s\"\n\n", van_ban_goc);

    /* DES - CBC */
    do_dai_ma = des_ma_hoa_cbc((const unsigned char *)van_ban_goc, do_dai_van_ban, khoa_des, iv_des, vung_ma);
    in_mang_hex("[DES - CBC] Ban ma (co dem PKCS#7): ", vung_ma, do_dai_ma);
    do_dai_giai = des_giai_ma_cbc(vung_ma, do_dai_ma, khoa_des, iv_des, vung_giai_ma);
    printf("[DES - CBC] Giai ma (%d bytes)     : \"%s\"\n\n", do_dai_giai, vung_giai_ma);

    /* DES - CTR */
    do_dai_ma = des_ma_hoa_ctr((const unsigned char *)van_ban_goc, do_dai_van_ban, khoa_des, iv_des, vung_ma);
    in_mang_hex("[DES - CTR] Ban ma (khong dem)    : ", vung_ma, do_dai_ma);
    do_dai_giai = des_giai_ma_ctr(vung_ma, do_dai_ma, khoa_des, iv_des, vung_giai_ma);
    printf("[DES - CTR] Giai ma (%d bytes)     : \"%s\"\n\n", do_dai_giai, vung_giai_ma);

    /* AES-128 - CBC */
    do_dai_ma = aes_ma_hoa_cbc((const unsigned char *)van_ban_goc, do_dai_van_ban, khoa_aes, iv_aes, vung_ma);
    in_mang_hex("[AES - CBC] Ban ma (co dem PKCS#7): ", vung_ma, do_dai_ma);
    do_dai_giai = aes_giai_ma_cbc(vung_ma, do_dai_ma, khoa_aes, iv_aes, vung_giai_ma);
    printf("[AES - CBC] Giai ma (%d bytes)     : \"%s\"\n\n", do_dai_giai, vung_giai_ma);

    /* AES-128 - CTR */
    do_dai_ma = aes_ma_hoa_ctr((const unsigned char *)van_ban_goc, do_dai_van_ban, khoa_aes, iv_aes, vung_ma);
    in_mang_hex("[AES - CTR] Ban ma (khong dem)    : ", vung_ma, do_dai_ma);
    do_dai_giai = aes_giai_ma_ctr(vung_ma, do_dai_ma, khoa_aes, iv_aes, vung_giai_ma);
    printf("[AES - CTR] Giai ma (%d bytes)     : \"%s\"\n", do_dai_giai, vung_giai_ma);
}

int main(void) {
    kiem_tra_test_vector_des();
    kiem_tra_test_vector_aes();
    kiem_tra_che_do_chuoi_bat_ky();
    return 0;
}
