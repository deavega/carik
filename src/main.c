/* Platform PSP: GU, tombol, berkas. Menggambar hanya saat ada perubahan supaya hemat baterai. */
#include "gfx.h"
#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspctrl.h>
#include <psppower.h>
#include <psprtc.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
PSP_MODULE_INFO("Carik", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(PSP_THREAD_ATTR_USER | PSP_THREAD_ATTR_VFPU);
PSP_HEAP_SIZE_KB(256);       /* semua data statis; heap hanya untuk pustaka C */

static unsigned __attribute__((aligned(64))) list[1 << 15];
static u32 __attribute__((aligned(16))) clut[16];
static volatile int quit; static char dir[256];
typedef struct { u16 u, v; u32 c; s16 x, y, z, _; } VT;
#define MAXQ 512
static VT q[MAXQ * 2]; static int nq; static const u8 *cur, *bound;      /* cur = tekstur antrian, 0 = polos */
static int texon = -1;

static void flush_(void) {
    if (!nq) return;
    if (cur) {
        if (texon != 1) { sceGuEnable(GU_TEXTURE_2D); texon = 1; }
        VT *m = sceGuGetMemory(nq * 2 * sizeof(VT)); memcpy(m, q, nq * 2 * sizeof(VT));
        sceGuDrawArray(GU_SPRITES, GU_TEXTURE_16BIT | GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, nq * 2, 0, m);
    } else {
        if (texon != 0) { sceGuDisable(GU_TEXTURE_2D); texon = 0; }
        VT *m = sceGuGetMemory(nq * 2 * sizeof(VT)); memcpy(m, q, nq * 2 * sizeof(VT));
        sceGuDrawArray(GU_SPRITES, GU_TEXTURE_16BIT | GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, nq * 2, 0, m);
    }
    nq = 0;
}
static void use(const Tex *t) {
    const u8 *p = t ? t->px : 0; if (nq && (cur != p || nq >= MAXQ)) flush_(); cur = p;
    if (t && bound != p) { sceGuTexImage(0, t->w, t->h, t->w, p); bound = p; }
}
static inline void quad(int u, int v, int w, int h, int x, int y, u32 c0, u32 c1) { VT *a = &q[nq++ * 2]; a[0] = (VT){u, v, c0, x, y, 0, 0}; a[1] = (VT){u + w, v + h, c1, x + w, y + h, 0, 0}; }
void px_rect(int x, int y, int w, int h, u32 c) { if (w <= 0 || h <= 0) return; use(0); quad(0, 0, 0, 0, x, y, c, c); q[nq * 2 - 1].x = x + w; q[nq * 2 - 1].y = y + h; }
void px_spr(const Tex *t, int u, int v, int w, int h, int x, int y, u32 c) { if (x >= SW || y >= SH || x + w <= 0 || y + h <= 0) return; use(t); quad(u, v, w, h, x, y, c, c); }
void px_grad(int x, int y, int w, int h, u32 t, u32 b) {
    flush_(); cur = 0; if (texon != 0) { sceGuDisable(GU_TEXTURE_2D); texon = 0; }
    VT *m = sceGuGetMemory(4 * sizeof(VT)); m[0] = (VT){0, 0, t, x, y, 0, 0}; m[1] = (VT){0, 0, t, x + w, y, 0, 0}; m[2] = (VT){0, 0, b, x, y + h, 0, 0}; m[3] = (VT){0, 0, b, x + w, y + h, 0, 0};
    sceGuShadeModel(GU_SMOOTH); sceGuDrawArray(GU_TRIANGLE_STRIP, GU_TEXTURE_16BIT | GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, 4, 0, m); sceGuShadeModel(GU_FLAT);
}
void px_clip(int x, int y, int w, int h) {
    flush_(); if (!w) { sceGuScissor(0, 0, SW, SH); return; }
    int x1 = x + w, y1 = y + h; if (x < 0) x = 0; if (y < 0) y = 0; if (x1 > SW) x1 = SW; if (y1 > SH) y1 = SH; if (x1 <= x) x1 = x + 1; if (y1 <= y) y1 = y + 1;
    sceGuScissor(x, y, x1 - x, y1 - y);
}
/* ================= berkas: selalu relatif terhadap folder EBOOT, jadi bisa di PSP/GAME maupun PSP/APP ================= */
static void J(char *o, const char *n, const char *x) { snprintf(o, 400, "%s%s%s", dir, n, x); }
static int ada(const char *a) { SceIoStat s; return sceIoGetstat(a, &s) >= 0; }
int plat_read(const char *n, void *p, int m) {
    char a[400]; J(a, n, "");
    if (!ada(a)) { J(a, n, ".tmp"); if (!ada(a)) { J(a, n, ".bak"); if (!ada(a)) return -1; } }      /* mati listrik di tengah penyimpanan */
    SceUID f = sceIoOpen(a, PSP_O_RDONLY, 0); if (f < 0) return -1; int r = 0, k; while (r < m && (k = sceIoRead(f, (char *)p + r, m - r)) > 0) r += k; int u = sceIoLseek32(f, 0, PSP_SEEK_END); sceIoClose(f); return u;
}
int plat_write(const char *n, const void *p, int z, int cad) {
    char a[400], t[400], b[400]; J(a, n, ""); J(t, n, ".tmp"); J(b, n, ".bak"); scePowerLock(0);
    SceUID f = sceIoOpen(t, PSP_O_WRONLY | PSP_O_CREAT | PSP_O_TRUNC, 0777); int ok = 0;
    if (f >= 0) { ok = sceIoWrite(f, p, z) == z; if (sceIoClose(f) < 0) ok = 0; SceIoStat s; if (ok && (sceIoGetstat(t, &s) < 0 || s.st_size != z)) ok = 0; }
    if (ok) { if (ada(a)) { if (cad) { sceIoRemove(b); if (sceIoRename(a, b) < 0) sceIoRemove(a); } else sceIoRemove(a); } ok = sceIoRename(t, a) >= 0; } else sceIoRemove(t);
    scePowerUnlock(0); return ok;
}
int plat_del(const char *n) { char a[400]; J(a, n, ""); return sceIoRemove(a) >= 0; }
void plat_mkdir(const char *n) { char a[400]; J(a, n, ""); sceIoMkdir(a, 0777); }
int plat_list(const char *d, void (*cb)(const char *, u32)) {
    char a[400]; J(a, d, ""); SceUID q = sceIoDopen(a); if (q < 0) return -1; static SceIoDirent e; memset(&e, 0, sizeof e);
    while (sceIoDread(q, &e) > 0) {
        if (!FIO_S_ISDIR(e.d_stat.st_mode)) { ScePspDateTime *t = &e.d_stat.sce_st_mtime; int n = strlen(e.d_name); u32 w = ((((t->year - 2000) * 12 + t->month) * 31 + t->day) * 24 + t->hour) * 3600u / 4 + (t->minute * 60 + t->second) / 4;
            if (n > 8 && !strcmp(e.d_name + n - 8, ".txt.tmp")) { char o[400], s[300]; snprintf(s, 300, "%s/%.*s", d, n - 4, e.d_name); J(o, s, ""); if (!ada(o)) { char k[400]; J(k, s, ".tmp"); if (sceIoRename(k, o) >= 0) { e.d_name[n - 4] = 0; cb(e.d_name, w); } } }
            else cb(e.d_name, w); }
        memset(&e, 0, sizeof e);
    }
    sceIoDclose(q); return 0;
}
void plat_now(Waktu *w) { ScePspDateTime t; sceRtcGetCurrentClockLocalTime(&t); *w = (Waktu){t.year, t.month, t.day, t.hour, t.minute, t.second}; }

static int exit_cb(int a, int b, void *c) { quit = 1; return 0; }
static int cbth(SceSize a, void *b) { sceKernelRegisterExitCallback(sceKernelCreateCallback("exit", exit_cb, 0)); sceKernelSleepThreadCB(); return 0; }

static void *fbp[2]; static int back = 1;
static void begin(void) {
    sceGuStart(GU_DIRECT, list); sceGuDrawBufferList(GU_PSM_8888, fbp[back], 512); texon = -1; cur = bound = 0; nq = 0;
    sceGuScissor(0, 0, SW, SH);
    sceGuTexMode(GU_PSM_T4, 0, 0, GU_TRUE); sceGuClutMode(GU_PSM_8888, 0, 0xff, 0); sceGuClutLoad(2, clut); sceGuTexFunc(GU_TFX_MODULATE, GU_TCC_RGBA); sceGuTexFilter(GU_NEAREST, GU_NEAREST); sceGuTexWrap(GU_CLAMP, GU_CLAMP);
    sceGuEnable(GU_BLEND); sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0); sceGuShadeModel(GU_FLAT);
}
static void end(void) {
    flush_(); sceGuFinish(); sceGuSync(0, 0); sceDisplayWaitVblankStart();
    sceDisplaySetFrameBuf((void *)(0x44000000 + (u32)fbp[back]), 512, PSP_DISPLAY_PIXEL_FORMAT_8888, PSP_DISPLAY_SETBUF_NEXTFRAME); back ^= 1;
}
#ifdef UJI
static u32 tgb;
#endif
int main(int argc, char **argv) {
    int t = sceKernelCreateThread("cb", cbth, 0x11, 0x1000, 0, 0); if (t >= 0) sceKernelStartThread(t, 0, 0);
    if (argc && argv[0]) { snprintf(dir, sizeof dir, "%s", argv[0]); char *s = strrchr(dir, '/'); if (s) s[1] = 0; else dir[0] = 0; }
    fbp[0] = (void *)0; fbp[1] = (void *)(512 * 272 * 4);
    { u32 *v = (u32 *)0x44000000; for (int i = 0; i < 512 * 272; i++) v[i] = HEX(0xE6F4FF); sceDisplaySetMode(0, SW, SH); sceDisplaySetFrameBuf(v, 512, PSP_DISPLAY_PIXEL_FORMAT_8888, PSP_DISPLAY_SETBUF_NEXTFRAME); }
    sceKernelDcacheWritebackAll();
    for (int i = 0; i < 16; i++) clut[i] = 0xffffffu | ((u32)(i * 17) << 24);
    sceKernelDcacheWritebackAll();
    sceGuInit(); sceGuStart(GU_DIRECT, list); sceGuDrawBuffer(GU_PSM_8888, fbp[1], 512); sceGuDispBuffer(SW, SH, fbp[0], 512); sceGuOffset(2048 - SW / 2, 2048 - SH / 2); sceGuViewport(2048, 2048, SW, SH);
    sceGuEnable(GU_SCISSOR_TEST); sceGuDisable(GU_DEPTH_TEST); sceGuDisable(GU_CULL_FACE); sceGuDisable(GU_DITHER); sceGuFinish(); sceGuSync(0, 0); sceGuDisplay(GU_TRUE);
    app_init(); sceKernelDcacheWritebackAll();
    sceCtrlSetSamplingCycle(0); sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    static const u32 M[12] = {PSP_CTRL_UP, PSP_CTRL_DOWN, PSP_CTRL_LEFT, PSP_CTRL_RIGHT, PSP_CTRL_CROSS, PSP_CTRL_CIRCLE, PSP_CTRL_SQUARE, PSP_CTRL_TRIANGLE, PSP_CTRL_LTRIGGER, PSP_CTRL_RTRIGGER, PSP_CTRL_START, PSP_CTRL_SELECT};
    while (!quit) {
        SceCtrlData c; sceCtrlPeekBufferPositive(&c, 1);
#ifdef UJI
        c.Buttons = 0; c.Lx = c.Ly = 128;
#endif
        u32 k = 0; for (int i = 0; i < 12; i++) if (c.Buttons & M[i]) k |= 1u << i;
        int ax = c.Lx - 128, ay = c.Ly - 128; if (abs(ax) > abs(ay)) ay = 0; else ax = 0;
        if (ax < -80) k |= A_LEFT; if (ax > 80) k |= A_RIGHT; if (ay < -80) k |= A_UP; if (ay > 80) k |= A_DOWN;
#ifdef UJI   /* tombol dari naskah.txt: huruf = tombol, angka = ulangi, '.' = tunggu 30 bingkai, '!' = berhenti */
        { static char nk[2000]; static int p = -1, t, n; static const char K[] = "udlrxostLRPE^v<>"; if (p < 0) { p = 0; int z = plat_read("naskah.txt", nk, 1999); if (z < 0) z = 0; nk[z] = 0; }
          k = 0; if (t > 0) t--; else if (nk[p] == '!' || !nk[p]) { static int d; if (!d++) { app_flush(); char o[120]; int q = snprintf(o, 120, "bebas %d K, gambar terakhir %u us, folder %s\n", (int)sceKernelTotalFreeMemSize() / 1024, (unsigned)tgb, dir); plat_write("hasil.txt", o, q, 0); } } else if (nk[p] == '.') { t = 30; p++; } else if (nk[p] >= '0' && nk[p] <= '9') { n = 0; while (nk[p] >= '0' && nk[p] <= '9') n = n * 10 + nk[p++] - '0'; } else { const char *q = strchr(K, nk[p]); if (q) { k = 1u << (q - K); t = 2; if (n > 1) n--; else p++, n = 0; } else p++; } }
        u32 t0 = sceKernelGetSystemTimeLow(); if (app_update(k)) { begin(); app_draw(); flush_(); tgb = sceKernelGetSystemTimeLow() - t0; end(); } else sceDisplayWaitVblankStart(); continue;
#endif
        if (app_update(k)) { begin(); app_draw(); end(); } else sceDisplayWaitVblankStart();
    }
    app_flush(); sceGuTerm(); sceKernelExitGame(); return 0;
}
