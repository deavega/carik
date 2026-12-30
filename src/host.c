/* Simulator di komputer: host folder outdir "2026-12-30 14:35" < skrip tombol */
#define _GNU_SOURCE
#include "gfx.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
static u32 fb[SW * SH]; static int c0, c1 = SH, l0, l1 = SW; static const char *D; static Waktu w0; static long fr; static int penuh; long nw;
static void put(int x, int y, u32 c, int a) { if (x < l0 || x >= l1 || y < c0 || y >= c1) return; u32 *d = &fb[y * SW + x], o = 0; for (int s = 0; s < 24; s += 8) { int q = (*d >> s) & 255, p = (c >> s) & 255; o |= (u32)((q * (255 - a) + p * a + 127) / 255) << s; } *d = o; }
void px_clip(int x, int y, int w, int h) { if (!w) { l0 = c0 = 0; l1 = SW; c1 = SH; return; } l0 = x; c0 = y; l1 = x + w; c1 = y + h; }
void px_rect(int x, int y, int w, int h, u32 c) { for (int j = y; j < y + h; j++) for (int i = x; i < x + w; i++) put(i, j, c, c >> 24); }
void px_grad(int x, int y, int w, int h, u32 t, u32 b) { for (int j = 0; j < h; j++) { u32 c = 0xff000000; for (int s = 0; s < 24; s += 8) c |= (u32)(((t >> s & 255) * (h - j) + (b >> s & 255) * j) / h) << s; px_rect(x, y + j, w, 1, c); } }
void px_spr(const Tex *t, int u, int v, int w, int h, int x, int y, u32 c) {
    if (!t->px || u + w > t->w || v + h > t->h) { printf("SPRITE SALAH %d %d %d %d\n", u, v, w, h); abort(); }
    for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) { int X = (u + i) >> 1, Y = v + j, bw = t->w >> 1; int off = (Y / 8) * bw * 8 + (X / 16) * 128 + (Y % 8) * 16 + X % 16; int a = t->px[off] >> (((u + i) & 1) * 4) & 15; if (a) put(x + i, y + j, c, a * 17 * (int)(c >> 24) / 255); }
}
void plat_now(Waktu *w) { *w = w0; int s = w->jam * 3600 + w->mnt * 60 + fr / 60; w->jam = s / 3600 % 24; w->mnt = s / 60 % 60; w->dtk = s % 60; }
static char *J(const char *n) { static char b[4][400]; static int k; k = (k + 1) & 3; snprintf(b[k], 400, "%s/%s", D, n); return b[k]; }
int plat_read(const char *n, void *p, int m) { FILE *f = fopen(J(n), "rb"); if (!f) return -1; int r = fread(p, 1, m, f); (void)r; fseek(f, 0, 2); r = ftell(f); fclose(f); return r; }
int plat_write(const char *n, const void *p, int k, int cad) { nw++; if (penuh) return 0; char t[420]; snprintf(t, 420, "%s.tmp", J(n)); FILE *f = fopen(t, "wb"); if (!f) return 0; fwrite(p, 1, k, f); fclose(f); if (cad) { char b[420]; snprintf(b, 420, "%s.bak", J(n)); rename(J(n), b); } return !rename(t, J(n)); }
int plat_del(const char *n) { return !unlink(J(n)); } void plat_mkdir(const char *n) { mkdir(J(n), 0777); }
int plat_list(const char *d, void (*cb)(const char *, u32)) { DIR *q = opendir(J(d)); if (!q) return -1; struct dirent *e; while ((e = readdir(q))) { char a[700]; struct stat s; snprintf(a, 700, "%s/%s", J(d), e->d_name); if (!stat(a, &s) && S_ISREG(s.st_mode)) cb(e->d_name, s.st_mtime); } closedir(q); return 0; }
static void shot(const char *d, const char *n) { char b[300]; snprintf(b, 300, "%s/%s.ppm", d, n); FILE *f = fopen(b, "wb"); fprintf(f, "P6 %d %d 255\n", SW, SH); for (int i = 0; i < SW * SH; i++) { u8 q[3] = {fb[i], fb[i] >> 8, fb[i] >> 16}; fwrite(q, 1, 3, f); } fclose(f); }
static void up(u32 b) { fr++; if (app_update(b)) app_draw(); }
static void tekan(u32 b) { up(b); up(0); up(0); }
static int kx, ky; static void ketik(int c) { static const char *R[3] = {"qwertyuiop", "asdfghjkl'", " zxcvbnm"}; if (c == '_') { tekan(K_T); return; } if (c == '+') { tekan(K_R); return; }
    for (int y = 0; y < 3; y++) { const char *p = strchr(R[y], c); if (!p) continue; int x = p - R[y]; while (ky < y) tekan(K_DOWN), ky++; while (ky > y) tekan(K_UP), ky--; while (kx < x) tekan(K_RIGHT), kx++; while (kx > x) tekan(K_LEFT), kx--; tekan(K_X); return; } }
int main(int c, char **v) {
    D = v[1]; sscanf(v[3], "%d-%d-%d %d:%d", &w0.th, &w0.bl, &w0.tg, &w0.jam, &w0.mnt); app_init(); char w[256]; const char *K = "udlrxostLRPE^v<>"; (void)c;
    while (scanf("%255s", w) == 1) {
        if (*w == '@') { app_draw(); shot(v[2], w + 1); continue; }
        if (*w == '=') { kx = 4; ky = 1; for (char *p = w + 1; *p; p++) ketik(*p); continue; }
        if (*w == '.') { int k = atoi(w + 1); while (k--) up(0); continue; }
        if (!strcmp(w, "PENUH")) { penuh ^= 1; continue; }
        if (!strncmp(w, "RAND", 4)) { srand(atoi(w + 4)); for (int i = 0; i < 150000; i++) { u32 k = rand() % 3 ? 0 : 1u << (rand() % 16); if (k == K_START && rand() % 3) k = K_X; if (k == K_O && rand() % 2) k = K_X; int h = rand() % 5 ? 1 : 40; while (h--) { fr++; if (app_update(k) && rand() % 6 == 0) app_draw(); } fr++; if (app_update(0) && rand() % 10 == 0) app_draw(); } printf("RAND ok, tulis %ld\n", nw); continue; }
        int m = 1; char *p = w; if (*p >= '0' && *p <= '9') m = strtol(p, &p, 10); while (m--) tekan(1u << (strchr(K, *p) - K));
    }
    app_flush(); return 0;
}
