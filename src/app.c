/* Carik - catatan, tugas, kalender, dan agenda untuk PSP. Inti aplikasi (bebas platform). */
#include "aset.h"
#include "data.h"

/* ================= tema ================= */
enum { C_BG, C_BG2, C_CARD, C_SEL, C_TX, C_MU, C_LN, C_AC, C_AF, C_ON, C_WR, C_NN };   /* AC aksen teks, AF aksen bidang, ON teks di atas AF, WR peringatan */
#define NTEMA 6
#define GELAP 5
static const char *const NT_[NTEMA] = {"Langit", "Mint", "Lavender", "Persik", "Lemon", "Gelap"};
static const u32 PAL[NTEMA][C_NN] = {
    {HEX(0xE6F4FF), HEX(0xCDE6FD), HEX(0xFFFFFF), HEX(0xD6ECFF), HEX(0x1F2A3C), HEX(0x5B687E), HEX(0xB9D8F2), HEX(0x1F639C), HEX(0x94CDF7), HEX(0x14283C), HEX(0xB2432A)},
    {HEX(0xE5F9F1), HEX(0xCBF0E3), HEX(0xFFFFFF), HEX(0xCDF3E6), HEX(0x1F2A3C), HEX(0x56667A), HEX(0xB4E0D2), HEX(0x14705F), HEX(0x8CE0C8), HEX(0x12302A), HEX(0xB2432A)},
    {HEX(0xF3EFFF), HEX(0xE0D8FC), HEX(0xFFFFFF), HEX(0xE6DEFF), HEX(0x1F2A3C), HEX(0x5F6680), HEX(0xD0C5F0), HEX(0x5F43B0), HEX(0xC2B0F9), HEX(0x231A40), HEX(0xB2432A)},
    {HEX(0xFFF3E7), HEX(0xFFE1C9), HEX(0xFFFFFF), HEX(0xFFE6D0), HEX(0x2A2A3C), HEX(0x6A6472), HEX(0xF0D0B4), HEX(0x9C4A14), HEX(0xFFC195), HEX(0x3C2210), HEX(0xA83A24)},
    {HEX(0xFFFBE6), HEX(0xFBF0B8), HEX(0xFFFFFF), HEX(0xFDF2BE), HEX(0x2A2C3C), HEX(0x66677A), HEX(0xE8DC9E), HEX(0x725700), HEX(0xFADF72), HEX(0x352A06), HEX(0xA83A24)},
    {HEX(0x171E2B), HEX(0x0F141E), HEX(0x212A3A), HEX(0x2F3C53), HEX(0xEEF2F8), HEX(0x9AA8BD), HEX(0x303B4E), HEX(0x9FD3FA), HEX(0x8CC8F5), HEX(0x0F1E2E), HEX(0xF3A78D)}};
#define P(k) PAL[S.tema][k]
/* enam warna pastel untuk daftar dan kartu catatan: bidang + teks */
static const u32 PD[6][2] = {{HEX(0xA9DAFB), HEX(0x1F639C)}, {HEX(0xCDBDFF), HEX(0x5F43B0)}, {HEX(0x9BE8CF), HEX(0x14705F)}, {HEX(0xFFCDA3), HEX(0x9C4A14)}, {HEX(0xFFE68A), HEX(0x725700)}, {HEX(0xC8EE9B), HEX(0x3F6810)}};
static const char *const NW_[6] = {"Langit", "Lavender", "Mint", "Persik", "Lemon", "Pucuk"};
static u32 putih(u32 c, int m) { u32 o = 0xff000000u; for (int i = 0; i < 24; i += 8) { int v = c >> i & 255; o |= (u32)(v + (255 - v) * m / 255) << i; } return o; }
static u32 campur(u32 c, u32 d, int m) { u32 o = 0xff000000u; for (int i = 0; i < 24; i += 8) { int v = c >> i & 255, z = d >> i & 255; o |= (u32)(v + (z - v) * m / 255) << i; } return o; }
static u32 d_bid(int k) { return S.tema == GELAP ? campur(PD[k][0], P(C_BG), 150) : PD[k][0]; }
static u32 d_tek(int k) { return S.tema == GELAP ? PD[k][0] : PD[k][1]; }

/* ================= huruf & bentuk ================= */
static u16 AS[F_N][95];
static int utf(const char **s) {
    const u8 *p = (const u8 *)*s; int c = *p++;
    if (c >= 0xF0 && p[0] && p[1] && p[2]) { c = 0xFFFD; p += 3; } else if (c >= 0xE0 && p[0] && p[1]) { c = (c & 15) << 12 | (p[0] & 63) << 6 | (p[1] & 63); p += 2; } else if (c >= 0xC0 && p[0]) { c = (c & 31) << 6 | (p[0] & 63); p++; }
    *s = (const char *)p; return c;
}
static const Gl *glif(int f, int c) {
    if (c >= 32 && c < 127) { int k = AS[f][c - 32]; return k == 0xffff ? 0 : &GL[k]; }
    if (c < 32) return 0; int a = FO[f].g0, z = a + FO[f].n, b = z; while (a < b) { int m = (a + b) / 2; if (GL[m].cp < c) a = m + 1; else b = m; }
    if (a < z && GL[a].cp == c) return &GL[a];
    return c == 0xA0 ? glif(f, ' ') : f == F_P44 ? 0 : glif(f, '?');
}
static int lebar4(int f, const char *s, int n) { const char *e = s + n; int w = 0; while (s < e && *s) { const Gl *g = glif(f, utf(&s)); if (g) w += g->adv; } return w; }
static int lebar(int f, const char *s, int n) { return (lebar4(f, s, n) + 3) / 4; }
#define LB(f, s) lebar(f, s, 9999)
static int teks(int f, int x, int y, u32 c, const char *s, int n) {   /* y = garis dasar */
    const char *e = s + n; int w = x * 4;
    while (s < e && *s) { const Gl *g = glif(f, utf(&s)); if (!g) continue; if (g->h) px_spr(&TX[g->pg], g->x, g->y, g->w, g->h, ((w + 2) >> 2) + g->l, y - g->t, c); w += g->adv; }
    return (w + 3) / 4;
}
#define TS(f, x, y, c, s) teks(f, x, y, c, s, 9999)
static int tekspot(int f, int x, int y, u32 c, const char *s, int maks) {   /* potong dengan elipsis */
    if (LB(f, s) <= maks) return TS(f, x, y, c, s);
    const char *p = s, *q; int w = 0, el = LB(f, "…"); while (*p) { const char *r = p; const Gl *g = glif(f, utf(&r)); if (g) w += g->adv; if ((w + 3) / 4 + el > maks) break; p = r; } q = p; while (q > s && q[-1] == ' ') q--;
    x = teks(f, x, y, c, s, q - s); return TS(f, x, y, c, "…");
}
static void tengah(int f, int cx, int y, u32 c, const char *s) { TS(f, cx - LB(f, s) / 2, y, c, s); }
static void kanan(int f, int x, int y, u32 c, const char *s) { TS(f, x - LB(f, s), y, c, s); }
/* bungkus kata: panjang baris yang muat */
static int muat_brs(int f, const char *s, int n, int w) {
    const char *p = s, *e = s + n, *br = 0; int a = 0;
    while (p < e && *p != '\n') { const char *r = p; int c = utf(&r); const Gl *g = glif(f, c); if (g) a += g->adv; if (a > w * 4 && c != ' ' && p > s) return br ? br - s : p - s; p = r; if (p > e) p = e; if (c == ' ') br = p; }
    return p - s;
}
static int para(int f, int x, int y, int w, int lh, int maks, u32 c, const char *s) { int n = strlen(s); while (n > 0 && maks--) { int k = muat_brs(f, s, n, w); if (!maks && k < n) { tekspot(f, x, y, c, s, w); return y + lh; } teks(f, x, y, c, s, k); s += k; n -= k; y += lh; } return y; }
static void ikon(int i, int x, int y, u32 c) { const unsigned char *r = IC_R[i]; px_spr(&TI, r[0], r[1], r[2], r[3], x, y, c); }
static void kotak(int x, int y, int w, int h, int r, u32 c) {
    static const u8 RR[5] = {3, 4, 6, 8, 11}; int k = 4; while (k > 0 && (RR[k] > r || RR[k] * 2 > h || RR[k] * 2 > w)) k--;
    r = RR[k]; const unsigned char *q = IC_R[IC_D3 + k];
    px_spr(&TI, q[0], q[1], r, r, x, y, c); px_spr(&TI, q[0] + r, q[1], r, r, x + w - r, y, c); px_spr(&TI, q[0], q[1] + r, r, r, x, y + h - r, c); px_spr(&TI, q[0] + r, q[1] + r, r, r, x + w - r, y + h - r, c);
    px_rect(x + r, y, w - 2 * r, r, c); px_rect(x, y + r, w, h - 2 * r, c); px_rect(x + r, y + h - r, w - 2 * r, r, c);
}
static void bayang(int x, int y, int w, int h, int r) { u32 c = S.tema == GELAP ? 0x40000000 : ALPHA(HEX(0x2A4A6A), 16); kotak(x, y + 1, w, h, r, c); kotak(x, y + 2, w, h, r, c); }
static void kartu(int x, int y, int w, int h, int r, int pil) { bayang(x, y, w, h, r); if (pil) { kotak(x - 2, y - 2, w + 4, h + 4, r + 2, P(C_AC)); kotak(x, y, w, h, r, P(C_SEL)); } else kotak(x, y, w, h, r, P(C_CARD)); }
typedef struct { int ic; const char *t; } Hint;
static void petunjuk(const Hint *h, int n) {
    px_rect(0, 254, SW, 18, P(C_BG2)); int x = 12; static const char *const K[] = {"L", "R", "L R", "START", "SELECT", "ANALOG"};
    for (int i = 0; i < n; i++) {
        if (h[i].ic >= 0) { ikon(h[i].ic, x, 256, P(C_AC)); x += 17; }
        else if (h[i].ic == -7) { ikon(IC_KIRI, x, 257, P(C_AC)); ikon(IC_KANAN, x + 9, 257, P(C_AC)); x += 21; }
        else { const char *t = K[-h[i].ic - 1]; int w = LB(F_R11, t) + 8; kotak(x, 257, w, 13, 4, P(C_CARD)); TS(F_R11, x + 4, 267, P(C_AC), t); x += w + 4; }
        x = TS(F_R11, x, 267, P(C_MU), h[i].t) + 11;
    }
}
enum { H_L = -1, H_R = -2, H_LR = -3, H_ST = -4, H_SE = -5, H_AN = -6, H_KK = -7 };
#define HINT(...) do { static const Hint h_[] = {__VA_ARGS__}; petunjuk(h_, sizeof h_ / sizeof *h_); } while (0)

/* ================= keadaan ================= */
enum { T_HARI, T_KAL, T_TUGAS, T_CAT, T_N };
enum { A_PANEL, A_TGL, A_YAKIN, A_MENU, A_TENTANG, A_EDIT, A_BACA, A_CPANEL };
static int tab, tum[8], nt; static char pesan[64]; static int tpesan, segar = 3;
#define ATAS (nt ? tum[nt - 1] : -1)
static void buka(int a) { if (nt < 8) tum[nt++] = a; }
static void tutup(void) { if (nt) nt--; }
static void toast(const char *s) { salin(pesan, sizeof pesan, s, strlen(s)); tpesan = 130; segar = 2; }
static void simpan(int j) { if (!simpan_b(j)) toast(kunci[j] ? "Tidak disimpan: berkasnya terlalu besar" : "Gagal menyimpan. Cek sisa memori."); }
static void s_atur(void) { if (!simpan_atur()) toast("Gagal menyimpan setelan."); }

/* daftar baris yang sedang tampil: tugas/agenda atau judul bagian */
typedef struct { s16 b; int h; } Rw;                                    /* b < 0: judul bagian -(b)-1 */
static Rw R_[MB + 8]; static int nr, rs, rt;                             /* rs terpilih, rt teratas */
static const char *const JD[] = {"AGENDA", "TERLAMBAT", "HARI INI", "7 HARI KE DEPAN", "PENTING, TANPA TENGGAT", "SELESAI HARI INI"};
static int saring = -1;                                                  /* filter daftar di tab tugas */
static int kh, fok, kgeser;                                              /* kalender: hari terpilih, fokus panel kanan */
static u8 dot[42][3];
static void tambah_r(int b, int h) { if (nr < MB + 8) R_[nr++] = (Rw){b, h}; }
static int urut(const void *a, const void *b) {
    const Rw *p = a, *q = b; const Br *x = &B[p->b], *y = &B[q->b];
    if (x->jenis != y->jenis) return y->jenis - x->jenis;
    if (x->ok != y->ok) return x->ok - y->ok; if (x->ok && x->tok != y->tok) return y->tok - x->tok;
    if (p->h != q->h) { if (!p->h) return 1; if (!q->h) return -1; return p->h - q->h; }
    if (x->jenis == AGENDA && x->a != y->a) return x->a - y->a;
    if (x->pen != y->pen) return y->pen - x->pen; return p->b - q->b;
}
#define URUT(d) qsort(R_ + (d), nr - (d), sizeof(Rw), urut)
static void bagian(int j, int d) { if (nr == d) return; URUT(d); if (nr < MB + 8) { memmove(R_ + d + 1, R_ + d, (nr - d) * sizeof(Rw)); R_[d] = (Rw){-1 - j, 0}; nr++; } }
static void susun(void) {
    int lama = rs < nr && nr ? R_[rs].b : -99, lh = rs < nr && nr ? R_[rs].h : 0; nr = 0; int d;
    if (tab == T_HARI) {
        d = 0; for (int i = 0; i < nb; i++) if (B[i].jenis == AGENDA && jatuh(&B[i], HARI)) tambah_r(i, HARI); bagian(0, d);
        d = nr; for (int i = 0; i < nb; i++) if (B[i].jenis == TUGAS && !B[i].ok && B[i].tgl && B[i].tgl < HARI) tambah_r(i, B[i].tgl); bagian(1, d);
        d = nr; for (int i = 0; i < nb; i++) if (B[i].jenis == TUGAS && !B[i].ok && B[i].tgl == HARI) tambah_r(i, HARI); bagian(2, d);
        d = nr; for (int i = 0; i < nb; i++) if (B[i].jenis == TUGAS && !B[i].ok && !B[i].tgl && B[i].pen) tambah_r(i, 0); bagian(4, d);
        d = nr; for (int i = 0; i < nb; i++) if (B[i].jenis == AGENDA ? !(B[i].ul == U_HARI || B[i].ul == U_KERJA) : !B[i].ok) { int h = B[i].jenis == AGENDA ? berikut(&B[i], HARI + 1) : B[i].tgl; if (h > HARI && h <= HARI + 7) tambah_r(i, h); }
        if (nr > d) { /* campur agenda dan tugas menurut tanggal */
            for (int i = d + 1; i < nr; i++) { Rw r = R_[i]; int j = i; while (j > d && (R_[j - 1].h > r.h || (R_[j - 1].h == r.h && urut(&R_[j - 1], &r) > 0))) R_[j] = R_[j - 1], j--; R_[j] = r; }
            if (nr < MB + 8) { memmove(R_ + d + 1, R_ + d, (nr - d) * sizeof(Rw)); R_[d] = (Rw){-4, 0}; nr++; } }
        d = nr; for (int i = 0; i < nb; i++) if (B[i].jenis == TUGAS && B[i].ok && B[i].tok == HARI) tambah_r(i, B[i].tgl); bagian(5, d);
    } else if (tab == T_TUGAS) { for (int i = 0; i < nb; i++) if (B[i].jenis == TUGAS && (saring < 0 || B[i].daf == saring)) tambah_r(i, B[i].tgl); URUT(0); }
    else if (tab == T_KAL) {
        for (int i = 0; i < nb; i++) if (B[i].jenis == AGENDA ? jatuh(&B[i], kh) : B[i].tgl == kh) tambah_r(i, kh); URUT(0);
        int y, m, g; ke_tgl(kh, &y, &m, &g); int h0 = hari_dari(y, m, 1); h0 -= dow(h0); memset(dot, 0, sizeof dot);
        for (int i = 0; i < nb; i++) if (!B[i].ok) for (int k = 0; k < 42; k++) if (B[i].jenis == AGENDA ? jatuh(&B[i], h0 + k) : B[i].tgl == h0 + k) for (int z = 0; z < 3; z++) { if (dot[k][z] == B[i].daf + 1) break; if (!dot[k][z]) { dot[k][z] = B[i].daf + 1; break; } }
    }
    int tm = -1; rs = 0; if (lama >= 0) { for (int i = 0; i < nr; i++) if (R_[i].b == lama) { tm = i; if (R_[i].h == lh) break; } if (tm >= 0) rs = tm; }
    if (tm < 0 && tab == T_HARI) while (rs < nr - 1 && (R_[rs].b < 0 || (B[R_[rs].b].jenis == AGENDA && R_[rs].h == HARI && B[R_[rs].b].a >= 0 && (B[R_[rs].b].b > 0 ? B[R_[rs].b].b : B[R_[rs].b].a + 30) <= W.jam * 60 + W.mnt))) rs++;
    while (rs < nr - 1 && R_[rs].b < 0) rs++;
    if (nr && R_[rs].b < 0) while (rs > 0 && R_[rs].b < 0) rs--;
}
static void geser(int d) { int i = rs; do i += d > 0 ? 1 : -1; while (i >= 0 && i < nr && R_[i].b < 0); if (i >= 0 && i < nr) rs = i; else if (d < 0) rt = 0; }
static Br *terpilih(void) { return nr && rs < nr && R_[rs].b >= 0 ? &B[R_[rs].b] : 0; }

/* tandai selesai; tugas berulang melahirkan tugas berikutnya, dan pembatalan langsung menariknya kembali */
static int lahir_dari = -1, lahir_ul;
static void nama_hari(char *o, int cap, int h) {
    int s = h - HARI, y, m, d; ke_tgl(h, &y, &m, &d);
    if (!s) snprintf(o, cap, "Hari ini"); else if (s == 1) snprintf(o, cap, "Besok"); else if (s == -1) snprintf(o, cap, "Kemarin"); else if (y == W.th) snprintf(o, cap, "%s, %d %s", NHS[dow(h)], d, NBS[m - 1]); else snprintf(o, cap, "%d %s %d", d, NBS[m - 1], y);
}
static void centang(int i) {
    Br *b = &B[i]; b->ok ^= 1; b->tok = b->ok ? HARI : 0;
    if (b->ok && b->ul) {
        int h = b->tgl; Br c = *b; c.ok = 0; c.tok = 0; for (int k = 1; k < 3000; k++) if (jatuh(b, b->tgl + k) && b->tgl + k > HARI) { h = b->tgl + k; break; }
        if (h > b->tgl && nb < MB) { c.tgl = h; lahir_dari = i; lahir_ul = b->ul; b->ul = 0; B[nb++] = c; char s[64], t[32]; nama_hari(t, 32, h); snprintf(s, 64, "Selesai. Berikutnya: %s", t); toast(s); }
    } else if (!b->ok && lahir_dari == i) { b->ul = lahir_ul; nb--; lahir_dari = -1; }
    simpan(TUGAS);
}

/* ================= penyunting teks ================= */
#define EDC 16384
enum { E_CATAT, E_BARU, E_JUDUL, E_DAFTAR };
static char ed[EDC + 4]; static int en, ec, emaks, emode, eidx, ekotor, ediam, ero; static u16 ls[EDC + 2]; static int nls, egul, ejenis;
static int kr = 1, ks = 4, klay, ksh, kasi, kcx = 230;                   /* kr -1 = baris saran; ksh 0 biasa, 1 sekali, 2 kunci; kasi = spasi otomatis */
static char sug[4][28]; static int nsug, npre;
static int e_lebar(void) { return ATAS == A_BACA ? 440 : 440; }
static int baris1(void) { int i = 0; while (i < en && ed[i] != '\n') i++; return i; }
static int e_font(int o, int b1) { return emode == E_CATAT && o <= b1 ? F_B13 : F_R13; }
static void tata(void) { int b1 = baris1(), o = 0, w = e_lebar(); nls = 0; for (;;) { ls[nls++] = o; if (o >= en) break; int k = muat_brs(e_font(o, b1), ed + o, en - o, w); o += k; if (o < en && ed[o] == '\n') { o++; continue; } if (o >= en) break; } ls[nls] = en + 1; }
static int brs_kursor(int c) { int a = 0, b = nls - 1; while (a < b) { int m = (a + b + 1) / 2; if (ls[m] <= c) a = m; else b = m - 1; } return a; }
static int kapital(void) {                                              /* huruf besar otomatis */
    if (emode == E_DAFTAR) return ec == 0; int i = ec; while (i > 0 && ed[i - 1] == ' ') i--; if (!i || ed[i - 1] == '\n') return 1;
    if (i >= 2 && !strncmp(ed + i - 2, "- ", 2)) return 1; return i < ec && strchr(".?!", ed[i - 1]) != 0;
}
static int besar(void) { return ksh == 2 ? 1 : kapital() ^ (ksh == 1); }
static int huruf_(int c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
static void cari_saran(void) {
    nsug = npre = 0; if (!S.saran || ero) return; if (ec < en && huruf_((u8)ed[ec])) return;
    int a = ec; while (a > 0 && huruf_((u8)ed[a - 1]) && ec - a < 24) a--; if (a == ec || (a > 0 && (u8)ed[a - 1] >= 128)) return;
    npre = ec - a; char p[26]; for (int i = 0; i < npre; i++) p[i] = ed[a + i] | 32;
    for (const char *q = (const char *)KATA; *q && nsug < 4; q += strlen(q) + 1) if (q[0] == p[0] && !strncmp(q, p, npre) && q[npre] && strlen(q) < 28) strcpy(sug[nsug++], q);
    int kap = ed[a] < 'a', semua = kap && npre > 1 && ed[a + 1] < 'a'; for (int i = 0; i < nsug; i++) for (int k = 0; sug[i][k]; k++) if (semua || (kap && !k)) sug[i][k] -= 32;
}
static void ubah(void) { ekotor = 1; ediam = 0; tata(); cari_saran(); if (kr < 0 && !nsug) kr = 0; if (kr < 0 && ks >= nsug) ks = nsug - 1; }
static int sisip(const char *s, int n) { if (ero || en + n > emaks) { toast(ero ? "Berkas ini hanya bisa dibaca" : "Sudah penuh"); return 0; } memmove(ed + ec + n, ed + ec, en - ec); memcpy(ed + ec, s, n); en += n; ec += n; ed[en] = 0; return 1; }
static void buang(int n) { if (ero) return; if (n > ec) n = ec; memmove(ed + ec - n, ed + ec, en - ec); en -= n; ec -= n; ed[en] = 0; }
static int mundur1(int c) { if (c > 0) do c--; while (c > 0 && (ed[c] & 0xC0) == 0x80); return c; }
static int maju1(int c) { if (c < en) do c++; while (c < en && (ed[c] & 0xC0) == 0x80); return c; }
static void ketik(int c) {
    char s[2] = {c, 0}; if (c == ' ' && kasi) { kasi = 0; return; }
    if (strchr(".,?!:;)", c) && c && kasi && ec && ed[ec - 1] == ' ') buang(1);
    kasi = 0; if (c == '\n' && emode == E_CATAT) {                      /* lanjutkan butir "- " */
        int b = ec; while (b > 0 && ed[b - 1] != '\n') b--;
        if (ec - b == 2 && !strncmp(ed + b, "- ", 2)) buang(2); else if (ec - b > 2 && !strncmp(ed + b, "- ", 2)) { sisip("\n- ", 3); ubah(); return; }
    }
    if (sisip(s, 1) && ksh == 1) ksh = 0; ubah();
}
static void pakai_saran(int i) { if (i < 0 || i >= nsug) return; char s[32]; int n = snprintf(s, 32, "%s ", sug[i]); if (en - npre + n > emaks) { n--; if (en - npre + n > emaks) { toast("Sudah penuh"); return; } } buang(npre); sisip(s, n); kasi = s[n - 1] == ' '; ksh = ksh == 2 ? 2 : 0; ubah(); }
/* papan tik: baris r, tombol i -> kode + posisi satuan */
enum { Z_SH = 1, Z_BS, Z_LAY, Z_OK, Z_SP = ' ' };
static int nkey(int r) { return r < 2 ? 10 : r == 2 ? 9 : 6; }
static int key(int r, int i, int *x, int *w) {
    static const char *const K[2][3] = {{"qwertyuiop", "asdfghjkl'", " zxcvbnm "}, {"1234567890", "@#&()/:;\"'", "+-=?!%*_ "}};
    *w = 1; *x = i; if (r < 2) return K[klay][r][i];
    if (r == 2) { if (i == 8) { *w = 2; return Z_BS; } if (!klay && !i) return Z_SH; return K[klay][2][i]; }
    static const u8 X[6] = {0, 1, 2, 3, 7, 8}, L[6] = {1, 1, 1, 4, 1, 2}; static const char C[6] = {Z_LAY, ',', '-', Z_SP, '.', Z_OK}; *x = X[i]; *w = L[i]; return C[i];
}
static int tengah_k(int r, int i) { int x, w; if (r < 0) return i * 115 + 57; key(r, i, &x, &w); return x * 46 + w * 23; }
static void ke_baris(int r) { kr = r; int n = r < 0 ? nsug : nkey(r), z = 0, bd = 9999; for (int i = 0; i < n; i++) { int d = abs(tengah_k(r, i) - kcx); if (d < bd) bd = d, z = i; } ks = z; }

static int simpan_catatan(void) {
    if (!ekotor || emode != E_CATAT || ero) return 1; char a[80];
    if (eidx < 0) {
        int isi = 0; for (int i = 0; i < en; i++) if (ed[i] != ' ' && ed[i] != '\n') isi = 1; if (!isi) return 1;
        if (nn >= MN) { toast("Sudah 300 catatan. Hapus sebagian dulu."); return 0; }
        Nt *t = &N[nn]; memset(t, 0, sizeof *t); plat_now(&W); for (int k = 0; k < 99; k++) { snprintf(t->f, sizeof t->f, "%04d%02d%02d-%02d%02d%02d%s%.0d.txt", W.th, W.bl, W.tg, W.jam, W.mnt, W.dtk, k ? "-" : "", k); int ada = 0; for (int i = 0; i < nn; i++) ada |= !strcmp(N[i].f, t->f); if (!ada) break; }
        t->w = nn % 6; eidx = nn++;
    }
    jalur(a, N[eidx].f); if (!plat_write(a, ed, en, 0)) { toast("Gagal menyimpan. Cek sisa memori."); return 0; }
    static u32 naik; u32 mx = naik; for (int i = 0; i < nn; i++) if (N[i].mt > mx) mx = N[i].mt; naik = N[eidx].mt = mx + 1; ringkas_n(&N[eidx], ed, en); ekotor = 0; return 1;
}
static void mulai_edit(int m, int maks) { emode = m; emaks = maks; ec = en = strlen(ed); ekotor = 0; ero = 0; klay = 0; ksh = 0; kasi = 0; kr = 1; ks = 4; kcx = 207; egul = 0; tata(); cari_saran(); buka(A_EDIT); }
static int cs, ct;                                                       /* pilihan & gulir kisi catatan */
static void urut_catatan(int ikut) { char f[56] = ""; if (ikut >= 0 && ikut < nn) strcpy(f, N[ikut].f); qsort(N, nn, sizeof *N, banding_n); if (*f) for (int i = 0; i < nn; i++) if (!strcmp(N[i].f, f)) cs = i; if (cs >= nn) cs = nn ? nn - 1 : 0; }
static void buka_catatan(int i) {
    char a[80]; jalur(a, N[i].f); int n = plat_read(a, ed, EDC); if (n < 0) { toast("Catatan tidak bisa dibaca"); return; }
    ero = n > EDC; if (ero) { n = EDC; while (n > 0 && (ed[n - 1] & 0x80)) n--; toast("Catatan panjang: hanya 16 KB pertama, baca saja"); }
    int k = 0, o = n >= 3 && !memcmp(ed, "\xEF\xBB\xBF", 3) ? 3 : 0; for (int j = o; j < n; j++) if (ed[j] == '\r') { if (j + 1 < n && ed[j + 1] == '\n') continue; ed[k++] = '\n'; } else if (ed[j] == '\t') ed[k++] = ' '; else if (ed[j]) ed[k++] = ed[j];
    en = k; ed[en] = 0; emode = E_CATAT; emaks = EDC; eidx = i; ec = 0; ekotor = 0; egul = 0; tata(); buka(A_BACA);
}

/* ================= panel rincian ================= */
enum { Q_JUDUL, Q_JENIS, Q_TGL, Q_MULAI, Q_AKHIR, Q_DAFTAR, Q_PEN, Q_UL, Q_HAPUS };
static int pb, ps, yakin; static u8 pq[9]; static int npq; static int th_;     /* pb = indeks butir, th_ = hari di pemilih tanggal */
static void susun_panel(void) { static const u8 A[2][9] = {{Q_JUDUL, Q_JENIS, Q_TGL, Q_DAFTAR, Q_PEN, Q_UL, Q_HAPUS}, {Q_JUDUL, Q_JENIS, Q_TGL, Q_MULAI, Q_AKHIR, Q_DAFTAR, Q_UL, Q_HAPUS}}; int j = B[pb].jenis; memcpy(pq, A[j], 9); npq = j ? 8 : 7; if (ps >= npq) ps = npq - 1; }
static void buka_panel(int i, int baris) { pb = i; ps = 0; susun_panel(); for (int k = 0; k < npq; k++) if (pq[k] == baris) ps = k; buka(A_PANEL); }
static void baru(int jenis) { ejenis = jenis; if (nb >= MB) { toast("Sudah 600 butir. Bersihkan yang selesai lewat menu."); return; } ed[0] = 0; eidx = -1; mulai_edit(E_BARU, NJ - 1); }
static void selesai_edit(void) {
    if (emode == E_CATAT) { int i = eidx; if (!simpan_catatan()) { yakin = 3; buka(A_YAKIN); return; } if (eidx >= 0 && (i < 0 || i != eidx || 1)) { int e = eidx; urut_catatan(e); eidx = cs; } tutup(); if (ATAS == A_BACA) { if (eidx < 0) tutup(); else { egul = 0; tata(); } } return; }
    char t[NJ]; salin(t, NJ, ed, en); rapikan(t); for (char *p = t; (p = strstr(p, " | ")); ) p[1] = '/'; tutup();
    if (!*t) return;
    if (emode == E_BARU) {
        Br *b = &B[nb]; memset(b, 0, sizeof *b); strcpy(b->t, t); b->jenis = ejenis; b->a = b->b = -1; if (saring > 0 && tab == T_TUGAS) b->daf = saring; else b->daf = ejenis ? 1 : 0;
        b->tgl = tab == T_KAL ? kh : tab == T_HARI || ejenis ? HARI : 0; if (ejenis) { b->a = b->tgl == HARI ? (W.jam + 1) * 60 : 9 * 60; if (b->a > 23 * 60) b->a = 23 * 60; b->b = b->a + 60 > 1439 ? 1439 : b->a + 60; }
        nb++; simpan(ejenis); susun(); for (int i = 0; i < nr; i++) if (R_[i].b == nb - 1) rs = i; buka_panel(nb - 1, ejenis ? Q_MULAI : Q_TGL);
    } else if (emode == E_JUDUL) { strcpy(B[eidx].t, t); simpan(B[eidx].jenis); susun(); }
    else { for (char *p = t; *p; p++) if (*p == ',' || *p == '|') *p = ' '; rapikan(t); if (*t) { salin(DF[eidx], 16, t, strlen(t)); s_atur(); simpan(TUGAS); simpan(AGENDA); } }
}
static void ganti_tgl(Br *b, int h) { if (h < HMIN) h = HMIN; if (h > HMAX) h = HMAX; b->tgl = h; }
static void u_panel(u32 t, u32 r) {
    Br *b = &B[pb]; int q = pq[ps], d = r & K_LEFT ? -1 : r & K_RIGHT ? 1 : 0, j = b->jenis, u = 0;
    if (t & (K_O | K_START)) { tutup(); susun(); return; }
    if (r & K_UP) ps = (ps + npq - 1) % npq; if (r & K_DOWN) ps = (ps + 1) % npq; if (r & (K_UP | K_DOWN)) return;
    if (t & K_T && !j) { b->pen ^= 1; u = 1; }
    if (q == Q_JUDUL && t & K_X) { strcpy(ed, b->t); eidx = pb; mulai_edit(E_JUDUL, NJ - 1); return; }
    if (q == Q_JENIS && (d || t & K_X)) { b->jenis ^= 1; if (b->jenis) { if (!b->tgl) b->tgl = HARI; b->ok = 0; b->tok = 0; b->pen = 0; } else b->a = b->b = -1; lahir_dari = -1; susun_panel(); simpan(TUGAS); simpan(AGENDA); susun(); return; }
    if (q == Q_TGL) { if (d) ganti_tgl(b, b->tgl ? b->tgl + d : HARI), u = 1; if (t & K_S && !j) b->tgl = 0, b->ul = 0, u = 1; if (t & K_X) { th_ = b->tgl ? b->tgl : HARI; buka(A_TGL); return; } }
    if (q == Q_MULAI) {
        if (t & K_X) { if (b->a < 0) b->a = 540, b->b = 600; else b->a = b->b = -1; u = 1; }
        else if (d) { if (b->a < 0) b->a = 540, b->b = 600; else { int l = b->b > b->a ? b->b - b->a : 0; int a = (b->a / 15 + (d < 0 && b->a % 15 ? 0 : d)) * 15; if (a >= 0 && a <= 1425) { b->a = a; b->b = l ? (a + l > 1439 ? 1439 : a + l) : -1; } } u = 1; }
    }
    if (q == Q_AKHIR && b->a >= 0) { if (t & K_X) b->b = b->b > 0 ? -1 : b->a + 60 > 1439 ? 1439 : b->a + 60, u = 1; else if (d) { int e = b->b > 0 ? b->b == 1439 && d < 0 ? 1425 : (b->b / 15 + d) * 15 : b->a + (d > 0 ? 15 : 0); if (e > 1439) e = 1439; b->b = e > b->a ? e : -1; u = 1; } }
    if (q == Q_DAFTAR && (d || t & K_X)) b->daf = (b->daf + (d < 0 ? NDAF - 1 : 1)) % NDAF, u = 1;
    if (q == Q_PEN && (d || t & K_X)) b->pen ^= 1, u = 1;
    if (q == Q_UL && (d || t & K_X)) { b->ul = (b->ul + (d < 0 ? U_N - 1 : 1)) % U_N; if (b->ul && !b->tgl) b->tgl = HARI; u = 1; }
    if (q == Q_HAPUS && t & K_X) { yakin = 0; buka(A_YAKIN); return; }
    if (u) { lahir_dari = -1; simpan(j); susun(); }
}
static int bulan_geser(int h, int n) { int y, m, d; ke_tgl(h, &y, &m, &d); m += n; while (m < 1) m += 12, y--; while (m > 12) m -= 12, y++; int p = pjg_bln(y, m); h = hari_dari(y, m, d > p ? p : d); return h < HMIN ? HMIN : h > HMAX ? HMAX : h; }
static int gerak_tgl(int h, u32 r) { int z = h; if (r & K_LEFT) h--; if (r & K_RIGHT) h++; if (r & K_UP) h -= 7; if (r & K_DOWN) h += 7; if (r & (A_LEFT | A_UP)) h = bulan_geser(h, -1); if (r & (A_RIGHT | A_DOWN)) h = bulan_geser(h, 1); return h < HMIN || h > HMAX ? z : h; }
static void u_tgl(u32 t, u32 r) {
    th_ = gerak_tgl(th_, r); if (t & K_L) th_ = bulan_geser(th_, -1); if (t & K_R) th_ = bulan_geser(th_, 1); if (t & K_SELECT) th_ = HARI;
    if (t & K_O) tutup(); if (t & K_X) { B[pb].tgl = th_; lahir_dari = -1; tutup(); simpan(B[pb].jenis); susun(); }
}
static void bersihkan(void) { for (int i = nb - 1; i >= 0; i--) if (B[i].jenis == TUGAS && B[i].ok) hapus_b(i); lahir_dari = -1; simpan(TUGAS); rs = rt = 0; susun(); toast("Tugas selesai sudah dibersihkan"); }
static void u_yakin(u32 t) {   /* 0 butir, 1 catatan, 2 semua yang selesai, 3 keluar tanpa menyimpan */
    if (t & K_O) tutup();
    if (t & K_X) {
        tutup();
        if (yakin == 0) { int j = B[pb].jenis; hapus_b(pb); lahir_dari = -1; tutup(); simpan(j); susun(); toast("Dihapus"); }
        else if (yakin == 1) { char a[80]; jalur(a, N[cs].f); if (!plat_del(a)) { toast("Gagal menghapus"); return; } memmove(&N[cs], &N[cs + 1], (nn - 1 - cs) * sizeof *N); nn--; if (cs >= nn && cs) cs--; nt = 0; eidx = -1; ekotor = 0; s_atur(); toast("Catatan dihapus"); }
        else if (yakin == 3) { ekotor = 0; nt = 0; }
        else bersihkan();
    }
}
/* ----- pilihan catatan ----- */
static int cp;
static void u_cpanel(u32 t, u32 r) {
    Nt *n = &N[cs]; int d = r & K_LEFT ? 5 : r & K_RIGHT ? 1 : 0; if (t & (K_O | K_T)) { tutup(); return; }
    if (r & K_UP) cp = (cp + 2) % 3; if (r & K_DOWN) cp = (cp + 1) % 3; if (r & (K_UP | K_DOWN)) return;
    if (cp == 0 && (d || t & K_X)) { n->w = (n->w + (d ? d : 1)) % 6; s_atur(); }
    if (cp == 1 && (d || t & K_X)) { n->pin ^= 1; urut_catatan(cs); eidx = cs; s_atur(); }
    if (cp == 2 && t & K_X) { yakin = 1; buka(A_YAKIN); }
}
/* ----- menu ----- */
static int ms; enum { M_TEMA, M_SARAN, M_DAF, M_BERSIH = M_DAF + NDAF, M_TTG, M_N };
static void u_menu(u32 t, u32 r) {
    if (t & (K_O | K_START)) { tutup(); return; } int d = r & K_LEFT ? -1 : r & K_RIGHT ? 1 : t & K_X ? 1 : 0;
    if (ms >= M_DAF && ms < M_BERSIH && r & (K_LEFT | K_RIGHT)) { int k = ms - M_DAF; k = k % 2 ? k - 1 : k + 1; ms = M_DAF + k; return; }
    if (r & K_UP) ms = ms > M_DAF && ms <= M_BERSIH ? (ms == M_BERSIH ? M_DAF + NDAF - 2 : ms - 2 < M_DAF ? M_SARAN : ms - 2) : ms == M_DAF ? M_SARAN : (ms + M_N - 1) % M_N;
    if (r & K_DOWN) ms = ms >= M_DAF && ms < M_BERSIH ? (ms + 2 >= M_BERSIH ? M_BERSIH : ms + 2) : (ms + 1) % M_N;
    if (r & (K_UP | K_DOWN)) return;
    if (ms == M_TEMA && d) { S.tema = (S.tema + (d < 0 ? NTEMA - 1 : 1)) % NTEMA; s_atur(); }
    if (ms == M_SARAN && d) { S.saran ^= 1; s_atur(); }
    if (ms >= M_DAF && ms < M_BERSIH && t & K_X) { eidx = ms - M_DAF; strcpy(ed, DF[eidx]); mulai_edit(E_DAFTAR, 15); }
    if (ms == M_BERSIH && t & K_X) { int n = 0; for (int i = 0; i < nb; i++) n += B[i].jenis == TUGAS && B[i].ok; if (!n) toast("Belum ada tugas yang selesai"); else { yakin = 2; buka(A_YAKIN); } }
    if (ms == M_TTG && t & K_X) buka(A_TENTANG);
}
/* ----- penyunting: tombol ----- */
static void naik_turun(int d) { int v = brs_kursor(ec), z = v + d; if (z < 0) { ec = 0; return; } if (z >= nls) { ec = en; return; } int b1 = baris1(); int x = lebar4(e_font(ls[v], b1), ed + ls[v], ec - ls[v]); int c = ls[z], e = z + 1 < nls ? ls[z + 1] - 1 : en, a = 0; while (c < e && ed[c] != '\n') { const char *p = ed + c; const Gl *g = glif(e_font(ls[z], b1), utf(&p)); int w = g ? g->adv : 0; if (a + w / 2 > x) break; a += w; c = p - ed; } ec = c; }
static void u_edit(u32 t, u32 r) {
    if (t & (K_O | K_START)) { selesai_edit(); return; }
    if (r & (A_LEFT | A_RIGHT | A_UP | A_DOWN)) { if (r & A_LEFT) ec = mundur1(ec); if (r & A_RIGHT) ec = maju1(ec); if (r & A_UP) naik_turun(-1); if (r & A_DOWN) naik_turun(1); kasi = 0; cari_saran(); if (kr < 0 && !nsug) ke_baris(0); if (kr < 0 && ks >= nsug) ks = nsug - 1; }
    if (r & K_S) { int n = ec - mundur1(ec); kasi = 0; if (n) buang(n), ubah(); }
    if (r & K_T) ketik(' ');
    if (t & K_R) pakai_saran(kr < 0 ? ks : 0);
    if (t & K_L) ksh = ksh == 2 ? 0 : ksh + 1;
    if (t & K_SELECT) { klay ^= 1; if (kr >= 0 && ks >= nkey(kr)) ks = nkey(kr) - 1; }
    int n = kr < 0 ? nsug : nkey(kr);
    if (r & K_LEFT) ks = (ks + n - 1) % n, kcx = tengah_k(kr, ks);
    if (r & K_RIGHT) ks = (ks + 1) % n, kcx = tengah_k(kr, ks);
    if (r & K_UP) ke_baris(kr == 0 ? (nsug ? -1 : 3) : kr < 0 ? 3 : kr - 1);
    if (r & K_DOWN) ke_baris(kr == 3 ? (nsug ? -1 : 0) : kr + 1);
    if (r & K_X) {
        if (kr < 0) { if (t & K_X) pakai_saran(ks); if (kr >= 0) ke_baris(kr); return; }
        int x, w, c = key(kr, ks, &x, &w);
        if (c == Z_SH) { if (t & K_X) ksh = ksh == 2 ? 0 : ksh + 1; } else if (c == Z_BS) { int m = ec - mundur1(ec); kasi = 0; if (m) buang(m), ubah(); } else if (c == Z_LAY) { if (t & K_X) klay ^= 1; }
        else if (c == Z_OK) { if (emode == E_CATAT) ketik('\n'); else if (t & K_X) selesai_edit(); }
        else ketik(c >= 'a' && c <= 'z' && besar() ? c - 32 : c);
    }
}
#define BARIS_B 11
static void u_baca(u32 t, u32 r) {
    if (t & (K_O | K_START)) { tutup(); return; } int m = nls - BARIS_B; if (m < 0) m = 0;
    if (r & (K_UP | A_UP)) egul--; if (r & (K_DOWN | A_DOWN)) egul++; if (r & (K_L | K_LEFT)) egul -= BARIS_B - 1; if (r & (K_R | K_RIGHT)) egul += BARIS_B - 1; if (egul > m) egul = m; if (egul < 0) egul = 0;
    if (t & K_X) { if (ero) { toast("Catatan ini hanya bisa dibaca di PSP"); return; } int g = egul; mulai_edit(E_CATAT, EDC); if (g < m) ec = g ? ls[g] : en; }
    if (t & K_T) { cp = 0; buka(A_CPANEL); }
}
/* ----- tab ----- */
static void ganti_tab(int d) { tab = (tab + d + T_N) % T_N; rs = rt = 0; nr = 0; fok = 0; if (tab == T_KAL) kh = HARI; susun(); }
static void u_tab(u32 t, u32 r) {
    if (t & K_START) { ms = 0; buka(A_MENU); return; }
    if (t & (K_L | K_R)) { ganti_tab(t & K_R ? 1 : -1); return; }
    if (tab == T_CAT) {
        if (t & K_S) { ed[0] = 0; eidx = -1; mulai_edit(E_CATAT, EDC); return; } if (!nn) return;
        if (r & (K_LEFT | A_LEFT) && cs) cs--; if (r & (K_RIGHT | A_RIGHT) && cs < nn - 1) cs++; if (r & (K_UP | A_UP) && cs >= 3) cs -= 3; if (r & (K_DOWN | A_DOWN)) { if (cs + 3 < nn) cs += 3; else if (cs / 3 < (nn - 1) / 3) cs = nn - 1; }
        if (t & K_X) buka_catatan(cs); if (t & K_T) { cp = 0; buka(A_CPANEL); } return;
    }
    if (tab == T_KAL && !fok) {
        int z = kh; kh = gerak_tgl(kh, r); if (t & K_SELECT) kh = HARI; if (kh != z) { nr = 0; rt = 0; susun(); }
        if (t & K_S) baru(AGENDA); if (t & (K_X | K_T)) { if (nr) fok = 1, rs = 0; else if (t & K_X) baru(AGENDA); } return;
    }
    if (tab == T_KAL && t & (K_O | K_LEFT)) { fok = 0; return; }
    if (tab == T_TUGAS && r & (K_LEFT | K_RIGHT)) { saring += r & K_RIGHT ? 1 : -1; if (saring < -1) saring = NDAF - 1; if (saring >= NDAF) saring = -1; nr = 0; rs = rt = 0; susun(); return; }
    if (r & (K_UP | A_UP)) geser(-1); if (r & (K_DOWN | A_DOWN)) geser(1);
    if (t & K_S) { baru(tab == T_KAL ? AGENDA : TUGAS); return; }
    if (t & K_SELECT) { baru(tab == T_KAL ? TUGAS : AGENDA); return; }
    Br *b = terpilih(); if (!b) return;
    if (t & K_T || (t & K_X && b->jenis == AGENDA)) { buka_panel(b - B, b->jenis ? Q_MULAI : Q_TGL); return; }
    if (t & K_X) centang(b - B);
}
int app_update(u32 h) {
    static u32 lama; static int tahan, hit, ingat = -1;
    if (++hit >= 60) {
        hit = 0; int m = W.mnt, g = HARI; plat_now(&W); HARI = hari_dari(W.th, W.bl, W.tg);
        if (m != W.mnt) segar = 2; if (g != HARI) { if (kh == g) kh = HARI; susun(); segar = 2; }
        int k = W.jam * 60 + W.mnt; if (k != ingat) { ingat = k; for (int i = 0; i < nb; i++) if (B[i].jenis == AGENDA && B[i].a == k && jatuh(&B[i], HARI)) { char s[64], j[40]; salin(j, 40, B[i].t, strlen(B[i].t)); snprintf(s, 64, "%02d.%02d  %s", W.jam, W.mnt, j); toast(s); tpesan = 600; } }
    }
    u32 t = h & ~lama, r = t; if (h == lama && h) { tahan++; if (tahan > 20 && tahan % (tahan > 90 ? 2 : 4) == 0) r = h & ~(K_O | K_START | K_SELECT | (ATAS == A_EDIT ? K_L | K_R : 0)); if (ATAS != A_EDIT) r &= ~(K_X | K_T | K_S); } else tahan = 0; lama = h;
    if (ekotor && ATAS == A_EDIT && emode == E_CATAT && ++ediam == 240) { simpan_catatan(); segar = 2; }
    if (t | r) {
        switch (ATAS) { case -1: u_tab(t, r); break; case A_PANEL: u_panel(t, r); break; case A_TGL: u_tgl(t, r); break; case A_YAKIN: u_yakin(t); break; case A_MENU: u_menu(t, r); break; case A_TENTANG: if (t & (K_O | K_X | K_START)) tutup(); break; case A_EDIT: u_edit(t, r); break; case A_BACA: u_baca(t, r); break; case A_CPANEL: u_cpanel(t, r); break; }
        segar = 2;
    }
    if (tpesan && !--tpesan) segar = 2;
    if (kgeser) segar = 2;
    if (segar) { segar--; return 1; } return 0;
}

/* ================= gambar ================= */
static void latar(void) { px_grad(0, 0, SW, SH, P(C_BG), P(C_BG2)); }
static void kepala(void) {
    static const char *const T[T_N] = {"Hari ini", "Kalender", "Tugas", "Catatan"}; static const int I[T_N] = {IC_SURYA, IC_KAL, IC_DAFTAR, IC_CATAT};
    bayang(10, 8, 366, 28, 11); kotak(10, 8, 366, 28, 11, P(C_CARD));
    for (int i = 0; i < T_N; i++) { int x = 12 + i * 91, w = LB(F_B13, T[i]) + 21; if (i == tab) kotak(x, 10, 89, 24, 11, P(C_AF)); u32 c = i == tab ? P(C_ON) : P(C_MU); int X = x + (89 - w) / 2; ikon(I[i], X, 14, c); TS(F_B13, X + 21, 27, c, T[i]); }
    char s[24]; snprintf(s, 24, "%02d.%02d", W.jam, W.mnt); kanan(F_P16, 468, 23, P(C_TX), s); snprintf(s, 24, "%s, %d %s", NHS[dow(HARI)], W.tg, NBS[W.bl - 1]); kanan(F_R11, 468, 36, P(C_MU), s);
}
static void pil_(int *x, int y, u32 bg, u32 c, const char *s) { int w = LB(F_R11, s) + 12; *x -= w; kotak(*x, y, w, 15, 6, bg); TS(F_R11, *x + 6, y + 11, c, s); *x -= 5; }
static void d_butir(const Rw *r, int x, int y, int w, int pil, int ringkas) {
    const Br *b = &B[r->b]; int kn = x + w - 8, g = S.tema == GELAP; kartu(x, y, w, 24, 8, pil);
    int lewat = 0; u32 ct_ = P(C_TX); int X = x + 9;
    if (b->jenis == AGENDA) {
        int k = W.jam * 60 + W.mnt; lewat = r->h < HARI || (r->h == HARI && b->a >= 0 && (b->b > 0 ? b->b : b->a + 30) <= k); int kini = r->h == HARI && b->a >= 0 && b->a <= k && !lewat;
        kotak(x + 6, y + 5, 6, 14, 3, d_bid(b->daf)); X = x + 18; char s[24]; if (b->a >= 0) { snprintf(s, 24, "%02d.%02d", b->a / 60, b->a % 60); TS(F_B13, X, y + 17, lewat ? P(C_MU) : d_tek(b->daf), s); X += 42; } else { TS(F_R11, X, y + 16, lewat ? P(C_MU) : d_tek(b->daf), "Seharian"); X += 52; }
        if (kini) pil_(&kn, y + 5, P(C_AF), P(C_ON), "kini"); else if (!ringkas && b->a >= 0 && b->b > 0 && r->h == HARI) { snprintf(s, 24, "s.d. %02d.%02d", b->b / 60, b->b % 60); kn -= LB(F_R11, s); TS(F_R11, kn, y + 16, P(C_MU), s); kn -= 6; }
        if (r->h != HARI && !ringkas) { char q[32]; nama_hari(q, 32, r->h); pil_(&kn, y + 5, g ? P(C_LN) : P(C_BG), P(C_MU), q); }
    } else {
        if (b->ok) { ikon(IC_BULATF, X, y + 4, d_bid(b->daf)); ikon(IC_CEK, X, y + 4, g ? P(C_BG) : PD[b->daf][1]); } else { ikon(IC_BULATF, X, y + 4, g ? P(C_CARD) : putih(PD[b->daf][0], 130)); ikon(IC_BULAT, X, y + 4, d_tek(b->daf)); } X += 23;
        if (b->tgl && !ringkas && !(tab == T_HARI && b->tgl == HARI)) { char q[32]; int tl = !b->ok && b->tgl < HARI; if (tl && HARI - b->tgl < 100) snprintf(q, 32, "telat %d hari", HARI - b->tgl); else nama_hari(q, 32, b->tgl); u32 k = tl ? P(C_WR) : b->tgl == HARI && !b->ok ? P(C_AC) : P(C_MU); pil_(&kn, y + 5, tl ? ALPHA(P(C_WR), 32) : g ? P(C_LN) : P(C_BG), k, q); }
        if (b->pen) { ikon(IC_BINTANG, kn - 14, y + 4, b->ok ? P(C_LN) : HEX(0xF2B21B)); kn -= 19; }
        lewat = b->ok;
    }
    if (b->ul && !ringkas) { ikon(IC_ULANG, kn - 14, y + 4, P(C_MU)); kn -= 19; }
    if (lewat) ct_ = P(C_MU); int x0 = X, x1 = tekspot(F_R13, X, y + 17, ct_, b->t, kn - X - 2); if (b->jenis == TUGAS && b->ok) px_rect(x0, y + 12, x1 - x0, 1, P(C_MU));
}
static int tinggi_r(int i) { return R_[i].b < 0 ? 19 : 28; }
static void d_daftar(int x, int y, int w, int h, int aktif, int ringkas) {
    if (rs < rt) rt = rs; if (rt > 0 && rt == rs && R_[rt - 1].b < 0) rt--;
    for (;;) { int s = 0; for (int i = rt; i <= rs && i < nr; i++) s += tinggi_r(i); if (s <= h || rt >= rs) break; rt++; }
    if (rt >= nr) rt = 0; int Y = y, i = rt, tot = 0; for (int k = 0; k < nr; k++) tot += tinggi_r(k);
    if (tot <= h) i = rt = 0;
    for (; i < nr && Y + tinggi_r(i) - 4 <= y + h; i++) { if (R_[i].b < 0) TS(F_R11, x + 2, Y + 12, R_[i].b == -2 ? P(C_WR) : P(C_AC), JD[-R_[i].b - 1]); else d_butir(&R_[i], x, Y, w, aktif && i == rs, ringkas); Y += tinggi_r(i); }
    if (tot > h) { int a = 0; for (int k = 0; k < rt; k++) a += tinggi_r(k); int z = h * h / tot; if (z < 14) z = 14; int p = (h - z) * a / (tot - h > 0 ? tot - h : 1); if (p > h - z || i >= nr) p = h - z; kotak(x + w + 4, y + p, 3, z, 3, P(C_AF)); }
}
static void kosong(int cx, int y, int ic, const char *a, const char *b) { kotak(cx - 20, y, 40, 40, 11, P(C_AF)); ikon(ic, cx - 8, y + 12, P(C_ON)); tengah(F_P16, cx, y + 64, P(C_TX), a); tengah(F_R11, cx, y + 82, P(C_MU), b); }
static void d_hari(void) {
    char s[64]; int g = S.tema == GELAP; bayang(10, 46, 146, 202, 11); kotak(10, 46, 146, 202, 11, g ? P(C_CARD) : P(C_AF)); u32 on = g ? P(C_TX) : P(C_ON), mu = g ? P(C_MU) : ALPHA(P(C_ON), 200);
    TS(F_P16, 24, 68, on, NH[dow(HARI)]); snprintf(s, 64, "%d", W.tg); TS(F_P44, 22, 110, on, s); snprintf(s, 64, "%s %d", NB[W.bl - 1], W.th); TS(F_R13, 24, 128, mu, s); const Lb *l = libur(HARI); if (l) tekspot(F_R11, 24, 143, g ? P(C_WR) : HEX(0x8A2E1A), l->n, 122);
    int n = 0, k = 0; for (int i = 0; i < nb; i++) if (B[i].jenis == TUGAS) { if (B[i].ok) { if (B[i].tok == HARI) k++, n++; } else if (B[i].tgl && B[i].tgl <= HARI) n++; }
    int bl = g ? P(C_LN) : ALPHA(0xffffff, 150); if (n) snprintf(s, 64, "%d dari %d tugas beres", k, n); else snprintf(s, 64, "Tidak ada tugas hari ini"); TS(F_R11, 24, 162, on, s); kotak(24, 167, 118, 8, 4, bl); if (n && k) kotak(24, 167, 118 * k / n < 10 ? 10 : 118 * k / n, 8, 4, g ? P(C_AF) : P(C_AC));
    /* agenda terdekat hari ini */
    int m = W.jam * 60 + W.mnt, z = -1; for (int i = 0; i < nb; i++) if (B[i].jenis == AGENDA && B[i].a > m && jatuh(&B[i], HARI) && (z < 0 || B[i].a < B[z].a)) z = i;
    kotak(18, 184, 130, 56, 8, g ? P(C_BG) : ALPHA(0xffffff, 165)); ikon(IC_JAM, 25, 189, g ? P(C_AC) : P(C_ON));
    if (z >= 0) { int d = B[z].a - m; if (d < 60) snprintf(s, 64, "%d menit lagi", d); else if (d % 60) snprintf(s, 64, "%d jam %d mnt lagi", d / 60, d % 60); else snprintf(s, 64, "%d jam lagi", d / 60); TS(F_R11, 45, 201, mu, s); para(F_B13, 27, 218, 114, 15, 2, on, B[z].t); }
    else { TS(F_R11, 45, 201, mu, "Agenda"); para(F_R11, 27, 217, 114, 13, 2, mu, "Tidak ada lagi agenda hari ini"); }
    if (nr) d_daftar(168, 46, 296, 206, 1, 0); else kosong(318, 92, IC_SURYA, "Hari ini lapang", "Tekan □ untuk tugas, SELECT untuk agenda");
    Br *b = terpilih(); if (!b) HINT({IC_BS, "tugas baru"}, {H_SE, "agenda baru"}, {H_LR, "tab"}, {H_ST, "menu"});
    else if (b->jenis) HINT({IC_BX, "rincian"}, {IC_BS, "tugas baru"}, {H_SE, "agenda baru"}, {H_LR, "tab"}, {H_ST, "menu"}); else HINT({IC_BX, "selesai"}, {IC_BT, "rincian"}, {IC_BS, "tugas baru"}, {H_SE, "agenda"}, {H_LR, "tab"}, {H_ST, "menu"});
}
static void d_bulan(int X, int Y, int cw, int ch, int sel, int titik, int aktif) {   /* kisi bulan */
    int y, m, d; char s[32]; ke_tgl(sel, &y, &m, &d); int h0 = hari_dari(y, m, 1), pj = pjg_bln(y, m), o = dow(h0); u32 mr = P(C_WR);
    snprintf(s, 32, "%s %d", NB[m - 1], y); TS(F_P16, X + 6, Y + 14, P(C_TX), s); ikon(IC_KIRI, X + cw * 7 - 34, Y + 3, P(C_AC)); ikon(IC_KANAN, X + cw * 7 - 14, Y + 3, P(C_AC));
    for (int i = 0; i < 7; i++) tengah(F_R11, X + i * cw + cw / 2, Y + 32, i > 4 ? mr : P(C_MU), NHS[i]);
    for (int k = 0; k < 42; k++) {
        int h = h0 - o + k, x = X + k % 7 * cw, yy = Y + 38 + k / 7 * ch, dl = h >= h0 && h < h0 + pj, Yy, M, D; if (!dl && (k >= 35 && h0 - o + 35 >= h0 + pj)) continue; ke_tgl(h, &Yy, &M, &D);
        if (h == sel) { if (aktif) kotak(x + 1, yy, cw - 2, ch - 2, 8, P(C_AC)); kotak(x + (aktif ? 3 : 1), yy + (aktif ? 2 : 0), cw - (aktif ? 6 : 2), ch - (aktif ? 6 : 2), 6, P(C_AF)); }
        else if (h == HARI) kotak(x + 1, yy, cw - 2, ch - 2, 8, P(C_SEL));
        const Lb *l = libur(h); u32 c = h == sel ? P(C_ON) : dow(h) == 6 || (l && !l->cuti) ? mr : l ? S.tema == GELAP ? PD[3][0] : PD[3][1] : P(C_TX); if (!dl) c = ALPHA(c, 90); snprintf(s, 32, "%d", D); tengah(h == HARI ? F_B13 : F_R13, x + cw / 2, yy + (titik ? 14 : ch / 2 + 4), c, s);
        if (titik) { int n = 0; while (n < 3 && dot[k][n]) n++; for (int i = 0; i < n; i++) ikon(IC_TITIK, x + cw / 2 - n * 7 / 2 + i * 7, yy + 17, dl ? (h == sel ? P(C_ON) : d_tek(dot[k][i] - 1)) : ALPHA(d_tek(dot[k][i] - 1), 90)); }
    }
}
static void d_kal(void) {
    char s[48]; bayang(10, 44, 262, 206, 11); kotak(10, 44, 262, 206, 11, P(C_CARD)); d_bulan(15, 47, 36, 27, kh, 1, !fok);
    int y, m, d; ke_tgl(kh, &y, &m, &d); snprintf(s, 48, "%s, %d %s", NH[dow(kh)], d, NBS[m - 1]); TS(F_P16, 284, 61, P(C_TX), s); const Lb *l = libur(kh); int z = 72;
    if (l) { tekspot(F_R11, 284, 76, l->cuti ? P(C_AC) : P(C_WR), l->n, 184); z = 84; }
    if (nr) d_daftar(284, z, 182, 250 - z, fok, 1); else { TS(F_R13, 284, z + 18, P(C_MU), "Belum ada agenda."); TS(F_R11, 284, z + 36, P(C_MU), "Tekan □ untuk menambah."); }
    if (fok) { Br *b = terpilih(); if (b && b->jenis == TUGAS) HINT({IC_BX, "selesai"}, {IC_BT, "rincian"}, {IC_BS, "agenda baru"}, {IC_BO, "ke kalender"}); else HINT({IC_BX, "rincian"}, {IC_BS, "agenda baru"}, {H_SE, "tugas baru"}, {IC_BO, "ke kalender"}); }
    else if (nr) HINT({IC_BS, "baru"}, {IC_BX, "pilih"}, {H_AN, "bulan"}, {H_SE, "hari ini"}, {H_LR, "tab"}, {H_ST, "menu"}); else HINT({IC_BS, "agenda baru"}, {H_AN, "bulan"}, {H_SE, "hari ini"}, {H_LR, "tab"}, {H_ST, "menu"});
}
static void d_tugas(void) {
    int w[NDAF + 1], tw = 0; for (int i = 0; i <= NDAF; i++) { w[i] = LB(F_R11, i ? DF[i - 1] : "Semua") + 16; tw += w[i] + 5; } int x = 12, sl = 0; for (int i = 0; i < saring + 1; i++) sl += w[i] + 5; if (tw > 456) { x = 240 - sl - w[saring + 1] / 2; if (x > 12) x = 12; if (x < 468 - tw) x = 468 - tw; }
    for (int i = 0; i <= NDAF; i++) { int on = i == saring + 1; kotak(x, 43, w[i], 18, 8, on ? (i ? d_bid(i - 1) : P(C_AF)) : P(C_CARD)); TS(F_R11, x + 8, 56, on ? (S.tema == GELAP && i ? P(C_TX) : i ? PD[i - 1][1] : P(C_ON)) : P(C_MU), i ? DF[i - 1] : "Semua"); x += w[i] + 5; }
    if (nr) d_daftar(12, 68, 452, 184, 1, 0); else kosong(240, 100, IC_CEK, saring < 0 ? "Belum ada tugas" : "Daftar ini kosong", "Tekan □ untuk menambah tugas");
    if (nr) HINT({IC_BX, "selesai"}, {IC_BT, "rincian"}, {IC_BS, "tugas baru"}, {H_LR, "tab"}, {H_ST, "menu"}); else HINT({IC_BS, "tugas baru"}, {H_LR, "tab"}, {H_ST, "menu"});
}
static u32 w_catat(int k) { return S.tema == GELAP ? campur(PD[k][0], P(C_BG), 185) : putih(PD[k][0], 70); }
static void d_cat(void) {
    if (!nn) { kosong(240, 90, IC_CATAT, "Belum ada catatan", "Tekan □ untuk menulis"); HINT({IC_BS, "catatan baru"}, {H_LR, "tab"}, {H_ST, "menu"}); return; }
    int br = cs / 3; if (br < ct) ct = br; if (br > ct + 2) ct = br - 2; if (ct > (nn - 1) / 3) ct = (nn - 1) / 3;
    for (int k = 0; k < 9 && ct * 3 + k < nn; k++) {
        int i = ct * 3 + k, x = 12 + k % 3 * 153, y = 45 + k / 3 * 69; Nt *n = &N[i]; bayang(x, y, 146, 63, 8); if (i == cs) kotak(x - 2, y - 2, 150, 67, 11, P(C_AC)); kotak(x, y, 146, 63, 8, w_catat(n->w));
        u32 c = S.tema == GELAP ? P(C_TX) : HEX(0x1F2A3C), m = S.tema == GELAP ? P(C_MU) : HEX(0x4A566A); if (n->pin) ikon(IC_SEMAT, x + 126, y + 6, d_tek(n->w));
        tekspot(F_B13, x + 10, y + 19, c, n->j[0] ? n->j : "(kosong)", n->pin ? 112 : 126); para(F_R11, x + 10, y + 35, 128, 14, 2, m, n->s);
    }
    int t = (nn + 2) / 3; if (t > 3) { int z = 201 * 3 / t; if (z < 14) z = 14; kotak(471, 45 + (201 - z) * ct / (t - 3), 3, z, 3, P(C_AF)); }
    HINT({IC_BX, "baca"}, {IC_BS, "catatan baru"}, {IC_BT, "warna, sematkan, hapus"}, {H_LR, "tab"}, {H_ST, "menu"});
}
static void redup(void) { px_rect(0, 0, SW, SH, ALPHA(HEX(0x142236), S.tema == GELAP ? 150 : 90)); }
static void baris_p(int x, int y, int w, int sel, int ic, u32 ci, const char *l, const char *v, int panah) {
    if (sel) kotak(x, y, w, 22, 6, P(C_SEL)); ikon(ic, x + 8, y + 3, ci); TS(F_R13, x + 32, y + 15, ci == P(C_WR) ? ci : P(C_TX), l); if (!v) return;
    int k = x + w - 10; if (sel && panah) { ikon(IC_KANAN, k - 8, y + 5, P(C_AC)); k -= 14; } int lw = LB(F_B13, v), mx = w - 130; if (lw > mx) lw = mx; tekspot(F_B13, k - lw, y + 15, P(C_AC), v, mx); if (sel && panah) ikon(IC_KIRI, k - lw - 14, y + 5, P(C_AC));
}
static void d_panel(void) {
    redup(); const Br *b = &B[pb]; int h = npq * 23 + 38, y = 134 - h / 2, x = 70, w = 340; char s[64]; if (y < 6) y = 6; kotak(x, y, w, h, 11, P(C_CARD)); kotak(x + 12, y + 10, 6, 14, 3, d_bid(b->daf)); TS(F_P16, x + 26, y + 23, P(C_TX), b->jenis ? "Agenda" : "Tugas");
    for (int i = 0; i < npq; i++) {
        static const char *const L[] = {"Judul", "Jenis", "Tanggal", "Mulai", "Selesai", "Daftar", "Penting", "Ulangi", "Hapus"}; static const int I[] = {IC_PENA, IC_DAFTAR, IC_KAL, IC_JAM, IC_JAM, IC_LABEL, IC_BINTANG, IC_ULANG, IC_SAMPAH}; int q = pq[i], pn = 1; const char *v = s; u32 c = P(C_MU);
        if (q == Q_JUDUL) v = b->t, pn = 0; if (q == Q_JENIS) v = b->jenis ? "Agenda" : "Tugas"; if (q == Q_TGL) { if (b->tgl) { int Y, m, d; ke_tgl(b->tgl, &Y, &m, &d); snprintf(s, 64, "%s, %d %s %d", NHS[dow(b->tgl)], d, NBS[m - 1], Y); } else strcpy(s, "Tanpa tenggat"); }
        if (q == Q_MULAI) { if (b->a < 0) strcpy(s, "Seharian"); else snprintf(s, 64, "%02d.%02d", b->a / 60, b->a % 60); } if (q == Q_AKHIR) { if (b->a < 0 || b->b < 0) strcpy(s, "-"); else snprintf(s, 64, "%02d.%02d", b->b / 60, b->b % 60); pn = b->a >= 0; }
        if (q == Q_DAFTAR) v = DF[b->daf], c = d_tek(b->daf); if (q == Q_PEN) v = b->pen ? "Ya" : "Tidak", c = b->pen ? HEX(0xF2B21B) : P(C_MU); if (q == Q_UL) v = NU[b->ul]; if (q == Q_HAPUS) v = 0, c = P(C_WR);
        baris_p(x + 6, y + 32 + i * 23, w - 12, i == ps, I[q], c, q == Q_TGL && !b->jenis ? "Tenggat" : L[q], v, pn);
    }
    int q = pq[ps]; if (q == Q_TGL && !b->jenis) HINT({H_KK, "geser"}, {IC_BX, "buka kalender"}, {IC_BS, "kosongkan"}, {IC_BO, "selesai"}); else if (q == Q_TGL) HINT({H_KK, "ganti"}, {IC_BX, "buka kalender"}, {IC_BO, "selesai"}); else if (q == Q_MULAI) HINT({H_KK, "ganti 15 menit"}, {IC_BX, "seharian"}, {IC_BO, "selesai"}); else if (q == Q_AKHIR) HINT({H_KK, "ganti 15 menit"}, {IC_BX, "tanpa jam selesai"}, {IC_BO, "selesai"}); else if (q == Q_JUDUL) HINT({IC_BX, "ubah judul"}, {IC_BO, "selesai"}); else if (q == Q_HAPUS) HINT({IC_BX, "hapus"}, {IC_BO, "selesai"}); else HINT({H_KK, "ganti"}, {IC_BO, "selesai"});
}
static void d_tgl(void) { redup(); kotak(107, 26, 266, 218, 11, P(C_CARD)); d_bulan(114, 34, 36, 28, th_, 0, 1); HINT({IC_BX, "pakai tanggal ini"}, {H_LR, "bulan"}, {H_SE, "hari ini"}, {IC_BO, "batal"}); }
static void d_yakin(void) {
    redup(); char s[64], j[36]; const char *a = yakin == 3 ? "Gagal menyimpan" : yakin == 2 ? "Bersihkan tugas selesai?" : "Hapus ini?"; if (yakin == 3) strcpy(s, "Memori penuh? Buang perubahan ini?"); else if (yakin == 2) { int n = 0; for (int i = 0; i < nb; i++) n += B[i].jenis == TUGAS && B[i].ok; snprintf(s, 64, "%d tugas akan dihapus.", n); } else { const char *q = yakin ? N[cs].j : B[pb].t; salin(j, 36, q, strlen(q)); snprintf(s, 64, "%s%s", j, strlen(q) > 35 ? "…" : ""); }
    kotak(100, 84, 280, 102, 11, P(C_CARD)); tengah(F_P16, 240, 112, P(C_TX), a); { int w = LB(F_R13, s); if (w > 256) w = 256; tekspot(F_R13, 240 - w / 2, 134, P(C_MU), s, 256); }
    kotak(116, 150, 120, 24, 8, P(C_SEL)); ikon(IC_BO, 146, 155, P(C_AC)); TS(F_B13, 166, 167, P(C_AC), "Batal"); kotak(244, 150, 120, 24, 8, ALPHA(P(C_WR), 40)); ikon(IC_BX, 272, 155, P(C_WR)); TS(F_B13, 292, 167, P(C_WR), yakin == 3 ? "Buang" : "Hapus");
}
static void d_cpanel(void) {
    redup(); const Nt *n = &N[cs]; kotak(90, 76, 300, 114, 11, P(C_CARD)); tekspot(F_P16, 106, 99, P(C_TX), n->j[0] ? n->j : "(kosong)", 268);
    baris_p(96, 110, 288, cp == 0, IC_TEMA, d_tek(n->w), "Warna", NW_[n->w], 1); baris_p(96, 134, 288, cp == 1, IC_SEMAT, P(C_MU), "Sematkan di atas", n->pin ? "Ya" : "Tidak", 1); baris_p(96, 158, 288, cp == 2, IC_SAMPAH, P(C_WR), "Hapus", 0, 0); HINT({IC_BX, "pilih"}, {H_KK, "ganti"}, {IC_BO, "selesai"});
}
static void d_menu(void) {
    latar(); TS(F_P16, 16, 28, P(C_TX), "Setelan"); bayang(10, 40, 460, 54, 11); kotak(10, 40, 460, 54, 11, P(C_CARD)); baris_p(14, 44, 452, ms == M_TEMA, IC_TEMA, P(C_MU), "Tema", NT_[S.tema], 1); baris_p(14, 68, 452, ms == M_SARAN, IC_PENA, P(C_MU), "Saran kata saat mengetik", S.saran ? "Nyala" : "Mati", 1);
    TS(F_R11, 18, 110, P(C_AC), "NAMA DAFTAR"); bayang(10, 116, 460, 78, 11); kotak(10, 116, 460, 78, 11, P(C_CARD));
    for (int i = 0; i < NDAF; i++) { int x = 14 + i % 2 * 227, y = 120 + i / 2 * 24; if (ms == M_DAF + i) kotak(x, y, 225, 22, 6, P(C_SEL)); kotak(x + 9, y + 4, 14, 14, 6, d_bid(i)); TS(F_R13, x + 32, y + 15, P(C_TX), DF[i]); if (ms == M_DAF + i) ikon(IC_PENA, x + 203, y + 3, P(C_AC)); }
    bayang(10, 198, 460, 52, 11); kotak(10, 198, 460, 52, 11, P(C_CARD)); baris_p(14, 201, 452, ms == M_BERSIH, IC_SAMPAH, P(C_MU), "Bersihkan tugas selesai", 0, 0); baris_p(14, 225, 452, ms == M_TTG, IC_INFO, P(C_MU), "Tentang Carik", 0, 0);
    if (ms >= M_DAF && ms < M_BERSIH) HINT({IC_BX, "ganti nama"}, {IC_BO, "kembali"}); else HINT({IC_BX, "pilih"}, {IC_BO, "kembali"});
}
static void d_tentang(void) {
    latar(); TS(F_P16, 16, 28, P(C_TX), "Carik 1.0"); kotak(10, 40, 460, 42, 11, P(C_CARD)); TS(F_R11, 24, 56, P(C_MU), "Dibuat oleh"); TS(F_B13, 24, 73, P(C_TX), "Dea Avega Editya"); TS(F_R11, 250, 56, P(C_MU), "Dikembangkan dengan model"); TS(F_B13, 250, 73, P(C_AC), "Claude Opus 5.6");
    char s[160]; int k[2] = {0}; for (int i = 0; i < nb; i++) k[B[i].jenis]++; snprintf(s, 160, "%d tugas, %d agenda, %d catatan. Semuanya berkas teks biasa di folder aplikasi, jadi bisa dibuka dan diubah di komputer lewat USB.", k[0], k[1], nn); int y = para(F_R13, 18, 104, 444, 18, 4, P(C_TX), s) + 6;
    if (nlewat) { snprintf(s, 160, "%d berkas catatan tidak ditampilkan (lebih dari 300, atau nama berkas terlalu panjang).", nlewat); y = para(F_R11, 18, y, 444, 14, 2, P(C_WR), s) + 4; }
    y = para(F_R11, 18, y, 444, 14, 2, P(C_MU), "Hari libur 2027: SKB 3 Menteri. Tahun lain hanya libur bertanggal tetap; tambahkan sendiri di libur.txt.") + 4;
    y = para(F_R11, 18, y, 444, 14, 2, P(C_MU), "Saran kata diolah dari wordfreq (Robyn Speer), data berlisensi CC BY-SA 4.0.") + 4; para(F_R11, 18, y, 444, 14, 2, P(C_MU), "Huruf: Inter dan Poppins (SIL Open Font License)."); HINT({IC_BO, "kembali"});
}
static void isi_teks(int x, int y, int lh, int nb_, u32 c, int kursor) {
    int b1 = baris1(); for (int k = 0; k < nb_ && egul + k < nls; k++) { int v = egul + k, e = v + 1 < nls ? ls[v + 1] : en; teks(e_font(ls[v], b1), x, y + k * lh, c, ed + ls[v], e - ls[v]); }
    if (kursor) { int v = brs_kursor(ec), X = x + lebar(e_font(ls[v], b1), ed + ls[v], ec - ls[v]), Y = y + (v - egul) * lh; if (X > x + e_lebar()) X = x + e_lebar(); px_rect(X, Y - 12, 2, 16, P(C_AC)); }
}
static void d_edit(void) {
    latar(); static const char *const J[] = {"Catatan", "Tugas baru", "Ubah judul", "Nama daftar"}; const char *j = emode == E_BARU && ejenis ? "Agenda baru" : emode == E_CATAT && eidx < 0 ? "Catatan baru" : J[emode]; TS(F_P16, 14, 23, P(C_TX), j); char s[24];
    if (emode == E_CATAT) kanan(F_R11, 466, 21, P(C_MU), ekotor ? "menulis…" : eidx >= 0 ? "tersimpan" : ""); else { snprintf(s, 24, "%d / %d", en, emaks); kanan(F_R11, 466, 21, P(C_MU), s); }
    int g = S.tema == GELAP, nv = 6; bayang(10, 30, 460, 112, 11); kotak(10, 30, 460, 112, 11, emode == E_CATAT && eidx >= 0 && !g ? putih(PD[N[eidx].w][0], 170) : P(C_CARD)); int v = brs_kursor(ec); if (v < egul) egul = v; if (v > egul + nv - 1) egul = v - nv + 1; if (egul > nls - 1) egul = nls - 1;
    if (!en) { const char *q = emode == E_CATAT ? "Baris pertama jadi judul" : emode == E_BARU ? (ejenis ? "Nama acara" : "Apa yang perlu dikerjakan?") : ""; TS(F_R13, 25, 50, P(C_MU), q); } isi_teks(20, 50, 17, nv, P(C_TX), 1); if (nls > nv) { int z = 100 * nv / nls; if (z < 12) z = 12; kotak(464, 36 + (100 - z) * egul / (nls - nv > 0 ? nls - nv : 1), 3, z, 3, P(C_AF)); }
    for (int i = 0; i < 4; i++) { int x = 10 + i * 116, on = kr < 0 && ks == i; if (i < nsug) { kotak(x, 146, 112, 19, 8, on ? P(C_AC) : P(C_AF)); int w = LB(F_B13, sug[i]); if (w > 104) w = 104; tekspot(F_B13, x + 56 - w / 2, 160, on ? (g ? P(C_BG) : 0xffffffff) : P(C_ON), sug[i], 104); } }
    int bs = besar();
    for (int r = 0; r < 4; r++) for (int i = 0; i < nkey(r); i++) {
        int x, w, c = key(r, i, &x, &w), X = 10 + x * 46, Y = 169 + r * 21, Wd = w * 46 - 2, on = r == kr && i == ks, kh_ = c < 5 || c == Z_OK; kotak(X, Y, Wd, 19, 6, on ? P(C_AC) : c == Z_SH && ksh ? P(C_AF) : kh_ ? P(C_SEL) : P(C_CARD)); u32 k = on ? (g ? P(C_BG) : 0xffffffff) : kh_ ? P(C_AC) : P(C_TX); int cx = X + Wd / 2;
        if (c == Z_SH) { ikon(bs ? IC_SHIFTF : IC_SHIFT, cx - 8, Y + 2, k); if (ksh == 2) px_rect(cx - 5, Y + 17, 10, 1, k); } else if (c == Z_BS) ikon(IC_HAPUS, cx - 8, Y + 2, k); else if (c == Z_LAY) tengah(F_R11, cx, Y + 13, k, klay ? "abc" : "123"); else if (c == Z_OK) { if (emode == E_CATAT) ikon(IC_ENTER, cx - 8, Y + 2, k); else ikon(IC_CEK, cx - 8, Y + 2, k); } else if (c == Z_SP) ikon(IC_SPASI, cx - 8, Y, k); else { char q[2] = {c >= 'a' && c <= 'z' && bs ? c - 32 : c, 0}; tengah(F_B13, cx, Y + 14, k, q); }
    }
    HINT({IC_BS, "hapus"}, {IC_BT, "spasi"}, {H_R, "saran"}, {H_L, "Aa"}, {H_SE, "123"}, {H_AN, "kursor"}, {IC_BO, "selesai"});
}
static void d_baca(void) {
    const Nt *n = &N[eidx]; u32 a = w_catat(n->w); px_grad(0, 0, SW, SH, S.tema == GELAP ? a : putih(PD[n->w][0], 150), a); int bw = 440, lh = 20; (void)bw; int b1 = baris1(); u32 c = S.tema == GELAP ? P(C_TX) : HEX(0x1F2A3C);
    for (int k = 0; k < BARIS_B && egul + k < nls; k++) { int v = egul + k, e = v + 1 < nls ? ls[v + 1] : en; teks(e_font(ls[v], b1), 18, 27 + k * lh + (egul == 0 && ls[v] > b1 ? 6 : 0), c, ed + ls[v], e - ls[v]); }
    if (nls > BARIS_B) { int z = 230 * BARIS_B / nls; if (z < 14) z = 14; kotak(471, 12 + (230 - z) * egul / (nls - BARIS_B), 3, z, 3, d_tek(n->w)); } if (n->pin) ikon(IC_SEMAT, 452, 12, d_tek(n->w));
    HINT({IC_BX, "ubah"}, {IC_BT, "warna, sematkan, hapus"}, {H_LR, "halaman"}, {IC_BO, "kembali"});
}
void app_draw(void) {
    int d = -1; for (int i = 0; i < nt; i++) if (tum[i] == A_MENU || tum[i] == A_TENTANG || tum[i] == A_EDIT || tum[i] == A_BACA) d = i;
    if (d < 0) { latar(); if (tab == T_HARI) d_hari(); else if (tab == T_KAL) d_kal(); else if (tab == T_TUGAS) d_tugas(); else d_cat(); kepala(); d = 0; }
    for (int i = d; i < nt; i++) switch (tum[i]) { case A_PANEL: if (i == nt - 1 || tum[i + 1] != A_TGL) d_panel(); break; case A_TGL: d_tgl(); break; case A_YAKIN: d_yakin(); break; case A_MENU: d_menu(); break; case A_TENTANG: d_tentang(); break; case A_EDIT: d_edit(); break; case A_BACA: d_baca(); break; case A_CPANEL: d_cpanel(); break; }
    if (tpesan) { int w = LB(F_B13, pesan) + 28, y = ATAS == A_EDIT ? 112 : 222; if (w > 460) w = 460; kotak(240 - w / 2, y, w, 26, 11, P(C_TX)); tekspot(F_B13, 254 - w / 2, y + 17, P(C_BG), pesan, w - 26); }
}
void app_flush(void) { if (ATAS == A_EDIT && emode == E_CATAT) simpan_catatan(); }
int app_init(void) {
    for (int f = 0; f < F_N; f++) for (int c = 0; c < 95; c++) { AS[f][c] = 0xffff; for (int i = FO[f].g0; i < FO[f].g0 + FO[f].n; i++) if (GL[i].cp == c + 32) { AS[f][c] = i; break; } }
    plat_now(&W); kh = HARI = hari_dari(W.th, W.bl, W.tg); plat_mkdir("catatan"); muat_catatan(); baca_atur(); if (S.tema >= NTEMA) S.tema = 0; urut_catatan(-1); muat_libur();
    baca_berkas(TUGAS, "tugas.txt"); int n0 = nb, sisa = 0; baca_berkas(AGENDA, "agenda.txt"); for (int i = n0; i < nb; i++) sisa |= B[i].jenis == TUGAS; if (sisa) { if (!kunci[1] && simpan_b(TUGAS)) simpan(AGENDA); else kunci[1] = 1; }
    if (kunci[0] || kunci[1]) toast(kunci[0] ? "tugas.txt: terlalu banyak atau baris > 159 huruf" : "agenda.txt: terlalu banyak atau baris > 159 huruf"), tpesan = 400; susun(); return 1;
}
