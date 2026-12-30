/* Antarmuka tipis antara inti aplikasi (app.c) dan platform (main.c di PSP, host.c di komputer) */
#pragma once
#include <stdint.h>
typedef uint32_t u32; typedef uint16_t u16; typedef uint8_t u8; typedef int8_t s8; typedef int16_t s16;
#define SW 480
#define SH 272
#define HEX(h) (0xff000000u | (((h) & 0xff) << 16) | ((h) & 0xff00) | (((h) >> 16) & 0xff))   /* PSP: ABGR */
#define ALPHA(c, a) (((c) & 0xffffffu) | ((u32)(a) << 24))
typedef struct { const u8 *px; u16 w, h; } Tex;            /* T4 swizzled */
void px_rect(int x, int y, int w, int h, u32 c);
void px_grad(int x, int y, int w, int h, u32 top, u32 bot);
void px_spr(const Tex *t, int u, int v, int w, int h, int x, int y, u32 c);
void px_clip(int x, int y, int w, int h);                  /* w = 0: seluruh layar */
typedef struct { int th, bl, tg, jam, mnt, dtk; } Waktu;
void plat_now(Waktu *w);
/* berkas, relatif terhadap folder aplikasi */
int plat_read(const char *nama, void *p, int maks);        /* ukuran berkas sebenarnya, atau -1 */
int plat_write(const char *nama, const void *p, int n, int cadang);  /* aman: tulis .tmp lalu ganti nama; cadang = simpan versi lama jadi .bak; 1 = berhasil */
int plat_del(const char *nama);
void plat_mkdir(const char *nama);
int plat_list(const char *dir, void (*cb)(const char *nama, u32 ubah));   /* ubah: waktu ubah, makin besar makin baru */
enum { K_UP = 1, K_DOWN = 2, K_LEFT = 4, K_RIGHT = 8, K_X = 16, K_O = 32, K_S = 64, K_T = 128, K_L = 256, K_R = 512, K_START = 1024, K_SELECT = 2048,
       A_UP = 4096, A_DOWN = 8192, A_LEFT = 16384, A_RIGHT = 32768 };
int app_init(void);
int app_update(u32 held);                                  /* 60x/detik; 1 = gambar ulang */
void app_draw(void);
void app_flush(void);
