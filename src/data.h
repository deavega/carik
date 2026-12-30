/* Tugas, agenda, catatan, setelan: struktur, tanggal, berkas teks */
#pragma once
#include "gfx.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
static Waktu W; static int HARI;                                        /* sekarang; HARI = nomor hari ini */
/* ---------- tanggal ---------- */
static int hari_dari(int y, int m, int d) { y -= m <= 2; int e = y / 400, a = y - e * 400, b = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1; return e * 146097 + a * 365 + a / 4 - a / 100 + b - 719468; }
static void ke_tgl(int z, int *y, int *m, int *d) { z += 719468; int e = z / 146097, a = z - e * 146097, t = (a - a / 1460 + a / 36524 - a / 146096) / 365, b = a - (365 * t + t / 4 - t / 100), p = (5 * b + 2) / 153; *d = b - (153 * p + 2) / 5 + 1; *m = p < 10 ? p + 3 : p - 9; *y = t + e * 400 + (*m <= 2); }
static int dow(int z) { return (z + 3) % 7; }                           /* 0 = Senin */
static int pjg_bln(int y, int m) { return m == 12 ? 31 : hari_dari(y, m + 1, 1) - hari_dari(y, m, 1); }
static const char *const NH[7] = {"Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu", "Minggu"}, *const NHS[7] = {"Sen", "Sel", "Rab", "Kam", "Jum", "Sab", "Min"};
static const char *const NB[12] = {"Januari", "Februari", "Maret", "April", "Mei", "Juni", "Juli", "Agustus", "September", "Oktober", "November", "Desember"}, *const NBS[12] = {"Jan", "Feb", "Mar", "Apr", "Mei", "Jun", "Jul", "Agu", "Sep", "Okt", "Nov", "Des"};
#define HMIN 10957    /* 2000-01-01 */
#define HMAX 47481    /* 2099-12-31 */
/* ---------- tugas & agenda ---------- */
#define NJ 160
#define MB 600
enum { TUGAS, AGENDA };
enum { U_TIDAK, U_HARI, U_KERJA, U_MINGGU, U_BULAN, U_TAHUN, U_N };
static const char *const NU[U_N] = {"Tidak", "Tiap hari", "Tiap hari kerja", "Tiap minggu", "Tiap bulan", "Tiap tahun"}, *const KU[U_N] = {"", "tiap hari", "tiap hari kerja", "tiap minggu", "tiap bulan", "tiap tahun"};
typedef struct { char t[NJ]; int tgl; s16 a, b; u8 jenis, pen, daf, ul, ok; int tok; } Br;   /* tgl 0 = tanpa tanggal; a,b menit mulai/selesai, a -1 = sepanjang hari; tok = hari selesai */
static Br B[MB]; static int nb; static int kunci[2];                    /* kunci: berkas gagal dibaca utuh, jangan ditimpa */
#define NDAF 6
static char DF[NDAF][16] = {"Umum", "Kerja", "Rumah", "Belanja", "Ide", "Ibadah"};
/* ---------- catatan ---------- */
#define MN 300
typedef struct { char f[56], j[64], s[110]; u8 w, pin; u32 mt; } Nt;
static Nt N[MN]; static int nn, nlewat;
static struct { u8 tema, saran, mulai; } S = {0, 1, 0};
#define NBUF (220 * 1024)
static char buf[NBUF];

static int jatuh(const Br *b, int h) {
    if (!b->tgl || h < b->tgl) return 0;
    switch (b->ul) {
    case U_TIDAK: return h == b->tgl; case U_HARI: return 1; case U_KERJA: return dow(h) < 5; case U_MINGGU: return (h - b->tgl) % 7 == 0;
    default: { int y, m, d, Y, M, D; ke_tgl(b->tgl, &y, &m, &d); ke_tgl(h, &Y, &M, &D); if (b->ul == U_TAHUN && m != M) return 0; int p = pjg_bln(Y, M); return D == (d > p ? p : d); }
    }
}
static int berikut(const Br *b, int h) { if (!b->tgl) return 0; if (h < b->tgl) h = b->tgl; for (int i = 0; i < 800; i++) if (jatuh(b, h + i)) return h + i; return 0; }
static void hapus_b(int i) { memmove(&B[i], &B[i + 1], (nb - 1 - i) * sizeof *B); nb--; }

/* potong UTF-8 tanpa membelah huruf */
static void salin(char *o, int cap, const char *s, int n) { if (n >= cap) { n = cap - 1; while (n > 0 && (s[n] & 0xC0) == 0x80) n--; } memcpy(o, s, n); o[n] = 0; }
static void rapikan(char *s) { char *p = s, *q = s; while (*p == ' ') p++; while (*p) *q++ = *p++; while (q > s && q[-1] == ' ') q--; *q = 0; }
static int angka(const char *s, int n) { int v = 0; while (n--) { if (*s < '0' || *s > '9') return -1; v = v * 10 + *s++ - '0'; } return v; }
static int baca_tgl(const char *s) { int y, m, d; if (strnlen(s, 10) < 10 || s[4] != '-' || s[7] != '-') return 0; y = angka(s, 4); m = angka(s + 5, 2); d = angka(s + 8, 2); if (y < 2000 || y > 2099 || m < 1 || m > 12 || d < 1 || d > pjg_bln(y, m)) return 0; return hari_dari(y, m, d); }
static int baca_jam(const char *s) { if (strnlen(s, 5) < 5 || (s[2] != '.' && s[2] != ':')) return -1; int j = angka(s, 2), m = angka(s + 3, 2); return j < 0 || j > 23 || m < 0 || m > 59 ? -1 : j * 60 + m; }
static int f_tgl(char *o, int cap, int z) { int y, m, d; ke_tgl(z, &y, &m, &d); return snprintf(o, cap, "%04d-%02d-%02d", y, m, d); }

/* bagian sesudah judul: "| 2026-12-31 | penting | @Kerja | tiap minggu". Yang tidak dikenal dikembalikan ke judul supaya tidak hilang. */
static int kepanjangan;
static void baca_ekor(Br *b, char *s) {
    char j[600]; char *p = strstr(s, " | "); if (p) *p = 0; snprintf(j, sizeof j, "%s", s);
    while (p) {
        char *f = p + 3; p = strstr(f, " | "); if (p) *p = 0; rapikan(f); int k = 0;
        if (baca_tgl(f) && strlen(f) == 10) b->tgl = baca_tgl(f), k = 1; else if (!strcmp(f, "penting")) b->pen = 1, k = 1;
        else if (!strncmp(f, "selesai ", 8) && baca_tgl(f + 8)) b->tok = baca_tgl(f + 8), k = 1;
        else if (*f == '@') { for (int i = 0; i < NDAF; i++) if (!strcmp(f + 1, DF[i])) { b->daf = i; k = 1; break; } }
        else for (int i = 1; i < U_N; i++) if (!strcmp(f, KU[i])) b->ul = i, k = 1;
        if (!k && *f) { int n = strlen(j); snprintf(j + n, sizeof j - n, " / %s", f); }
    }
    rapikan(j); if (strlen(j) >= NJ) kepanjangan = 1; salin(b->t, NJ, j, strlen(j)); if (b->ul && !b->tgl) b->tgl = HARI;
}
static void baca_baris(int jenis, char *s) {
    rapikan(s); if (!*s || *s == '#') return; if (nb >= MB) { kunci[jenis] = 1; return; }
    if (strlen(s) > 500) kunci[jenis] = 1; kepanjangan = 0;
    Br *b = &B[nb]; memset(b, 0, sizeof *b); b->a = b->b = -1; b->jenis = TUGAS;
    if (jenis == AGENDA && baca_tgl(s)) {
        b->jenis = AGENDA; b->tgl = baca_tgl(s); s += 10; while (*s == ' ') s++;
        char j1[8]; if (s[0] >= '0' && s[0] <= '9' && (s[1] == '.' || s[1] == ':') && strlen(s) >= 4) { snprintf(j1, 8, "0%.4s", s); if (baca_jam(j1) >= 0) { b->a = baca_jam(j1); s += 4; if (*s == '-') { snprintf(j1, 8, "%s%.5s", s[2] == '.' || s[2] == ':' ? "0" : "", s + 1); b->b = baca_jam(j1); if (b->b <= b->a) b->b = -1; while (*s && *s != '|') s++; } while (*s == ' ') s++; } }
        else if (baca_jam(s) >= 0) { b->a = baca_jam(s); s += 5; if (*s == '-' && baca_jam(s + 1) >= 0) { b->b = baca_jam(s + 1); s += 6; if (b->b <= b->a) b->b = -1; } while (*s == ' ') s++; }
        if (*s == '|') s++;
    } else if (s[0] == '[' && s[1] && s[2] == ']') { b->ok = s[1] == 'x' || s[1] == 'X'; s += 3; }
    rapikan(s); int t = b->tgl; baca_ekor(b, s); if (b->jenis == AGENDA) b->tgl = t; if (b->ok && !b->tok) b->tok = 1; if (kepanjangan) kunci[jenis] = 1; if (b->t[0]) nb++;
}
static int baca_berkas(int jenis, const char *f) {
    int n = plat_read(f, buf, NBUF - 1); if (n < 0) return 0; if (n >= NBUF) { kunci[jenis] = 1; n = NBUF - 1; } buf[n] = 0;
    char *p = buf; if (!memcmp(p, "\xEF\xBB\xBF", 3)) p += 3;
    while (p && *p) { char *e = strpbrk(p, "\r\n"); if (e) *e++ = 0; baca_baris(jenis, p); p = e; }
    return 1;
}
static int tulis_ekor(char *o, int cap, const Br *b) {
    int n = 0; char t[12]; if (b->jenis == TUGAS && b->tgl) f_tgl(t, 12, b->tgl), n += snprintf(o + n, cap - n, " | %s", t); if (b->pen) n += snprintf(o + n, cap - n, " | penting"); if (b->daf) n += snprintf(o + n, cap - n, " | @%s", DF[b->daf]); if (b->ul) n += snprintf(o + n, cap - n, " | %s", KU[b->ul]); if (b->ok && b->tok > 1) f_tgl(t, 12, b->tok), n += snprintf(o + n, cap - n, " | selesai %s", t); return n;
}
static int cadang[2] = {1, 1};
static int simpan_b(int jenis) {                                        /* 1 = berhasil */
    if (kunci[jenis]) return 0; int n = 0;
    for (int i = 0; i < nb; i++) if (B[i].jenis == jenis) {
        char t[32], e[128]; const Br *b = &B[i]; e[0] = 0; tulis_ekor(e, sizeof e, b);
        if (jenis == TUGAS) snprintf(t, 32, "[%c]", b->ok ? 'x' : ' ');
        else { int k = f_tgl(t, 32, b->tgl); if (b->a >= 0) { k += snprintf(t + k, 32 - k, " %02d.%02d", b->a / 60, b->a % 60); if (b->b > b->a) k += snprintf(t + k, 32 - k, "-%02d.%02d", b->b / 60, b->b % 60); } snprintf(t + k, 32 - k, " |"); }
        n += snprintf(buf + n, NBUF - n, "%s %s%s\n", t, b->t, e); if (n >= NBUF - 400) return 0;
    }
    int r = plat_write(jenis ? "agenda.txt" : "tugas.txt", buf, n, cadang[jenis]); if (r) cadang[jenis] = 0; return r;
}
static int simpan_atur(void) {
    int n = snprintf(buf, NBUF, "tema=%d\nsaran=%d\ndaftar=", S.tema, S.saran); for (int i = 0; i < NDAF; i++) n += snprintf(buf + n, NBUF - n, "%s%s", i ? "," : "", DF[i]); n += snprintf(buf + n, NBUF - n, "\n");
    for (int i = 0; i < nn; i++) if (N[i].w || N[i].pin) n += snprintf(buf + n, NBUF - n, "catatan=%s|%d|%d\n", N[i].f, N[i].w, N[i].pin);
    return plat_write("atur.txt", buf, n, 0);
}
static void baca_atur(void) {
    int n = plat_read("atur.txt", buf, NBUF - 1); if (n < 0) return; if (n >= NBUF) n = NBUF - 1; buf[n] = 0; char *p = buf;
    while (p && *p) {
        char *e = strpbrk(p, "\r\n"); if (e) *e++ = 0;
        if (!strncmp(p, "tema=", 5)) S.tema = atoi(p + 5); else if (!strncmp(p, "saran=", 6)) S.saran = atoi(p + 6) != 0;
        else if (!strncmp(p, "daftar=", 7)) { char *q = p + 7; for (int i = 0; i < NDAF && q; i++) { char *r = strchr(q, ','); if (r) *r++ = 0; rapikan(q); if (*q) salin(DF[i], 16, q, strlen(q)); q = r; } }
        else if (!strncmp(p, "catatan=", 8)) { char *q = strchr(p + 8, '|'); if (q) { *q++ = 0; for (int i = 0; i < nn; i++) if (!strcmp(N[i].f, p + 8)) { N[i].w = (u8)atoi(q) % NDAF; q = strchr(q, '|'); N[i].pin = q && q[1] == '1'; break; } } }
        p = e;
    }
}
/* judul + cuplikan dari awal isi */
static void ringkas_n(Nt *t, const char *s, int n) {
    const char *e = s + n; while (s < e && (*s == ' ' || *s == '\n' || *s == '\r')) s++;
    const char *q = s; while (q < e && *q != '\n' && *q != '\r') q++;
    salin(t->j, sizeof t->j, s, q - s); int k = 0; while (q < e && k < (int)sizeof t->s - 1) { char c = *q++; if (c == '\r') continue; if (c == '\n') { if (q + 1 < e && q[0] == '-' && q[1] == ' ') q += 2; if (k > 1 && k < (int)sizeof t->s - 6 && q < e && *q != '\n' && t->s[k - 1] != '.' && t->s[k - 1] != ' ') { memcpy(t->s + k, " ·", 3); k += 3; } c = ' '; } if (c == ' ' && (!k || t->s[k - 1] == ' ')) continue; t->s[k++] = c; }
    while (k > 0 && k == (int)sizeof t->s - 1 && (t->s[k - 1] & 0x80)) k--;
    t->s[k] = 0;
}
static void jalur(char *o, const char *f) { snprintf(o, 80, "catatan/%s", f); }
static void dapat_n(const char *f, u32 mt) {
    int l = strlen(f); if (l < 5 || f[0] == '.' || strcasecmp(f + l - 4, ".txt")) return; if (l >= (int)sizeof N->f || nn >= MN) { nlewat++; return; }
    Nt *t = &N[nn++]; memset(t, 0, sizeof *t); strcpy(t->f, f); t->mt = mt;
}
static int banding_n(const void *a, const void *b) { const Nt *x = a, *y = b; if (x->pin != y->pin) return y->pin - x->pin; return x->mt < y->mt ? 1 : x->mt > y->mt ? -1 : strcmp(y->f, x->f); }
static void muat_catatan(void) {
    nn = 0; plat_list("catatan", dapat_n); char a[80], k[700];
    for (int i = 0; i < nn; i++) { jalur(a, N[i].f); int n = plat_read(a, k, sizeof k); if (n > (int)sizeof k) n = sizeof k; if (n < 0) n = 0; int o = n >= 3 && !memcmp(k, "\xEF\xBB\xBF", 3) ? 3 : 0; ringkas_n(&N[i], k + o, n - o); }
}
/* ---------- hari libur ---------- */
typedef struct { int h; u8 cuti; char n[44]; } Lb; static Lb LB_[120]; static int nlb;
static const struct { u8 m, d, cuti; const char *n; } L27[] = {{1, 1, 0, "Tahun Baru 2027"}, {1, 5, 0, "Isra Mikraj Nabi Muhammad saw."}, {2, 5, 1, "Cuti bersama Imlek"}, {2, 6, 0, "Tahun Baru Imlek 2578"}, {3, 8, 0, "Nyepi, Tahun Baru Saka 1949"}, {3, 9, 1, "Cuti bersama Idulfitri"}, {3, 10, 0, "Idulfitri 1448 H"}, {3, 11, 0, "Idulfitri 1448 H"}, {3, 12, 1, "Cuti bersama Idulfitri"}, {3, 15, 1, "Cuti bersama Idulfitri"}, {3, 25, 1, "Cuti bersama Wafat Yesus Kristus"}, {3, 26, 0, "Wafat Yesus Kristus"}, {3, 28, 0, "Paskah"}, {5, 1, 0, "Hari Buruh Internasional"}, {5, 6, 0, "Kenaikan Yesus Kristus"}, {5, 17, 0, "Iduladha 1448 H"}, {5, 18, 1, "Cuti bersama Iduladha"}, {5, 19, 1, "Cuti bersama Waisak"}, {5, 20, 0, "Hari Raya Waisak 2571"}, {6, 1, 0, "Hari Lahir Pancasila"}, {6, 6, 0, "Tahun Baru Islam 1449 H"}, {8, 15, 0, "Maulid Nabi Muhammad saw."}, {8, 17, 0, "Hari Kemerdekaan RI"}, {12, 24, 1, "Cuti bersama Natal"}, {12, 25, 0, "Hari Raya Natal"}, {12, 26, 0, "Isra Mikraj Nabi Muhammad saw."}};
static void muat_libur(void) {   /* bawaan 2027 + libur.txt: "2028-01-01 Tahun Baru" atau "2028-01-02 cuti Nama" */
    nlb = 0; for (unsigned i = 0; i < sizeof L27 / sizeof *L27; i++) { Lb *l = &LB_[nlb++]; l->h = hari_dari(2027, L27[i].m, L27[i].d); l->cuti = L27[i].cuti; snprintf(l->n, 44, "%s", L27[i].n); }
    int n = plat_read("libur.txt", buf, NBUF - 1); if (n < 0) return; if (n >= NBUF) n = NBUF - 1; buf[n] = 0; char *p = buf;
    while (p && *p) { char *e = strpbrk(p, "\r\n"); if (e) *e++ = 0; int h = baca_tgl(p); if (h && nlb < 120) { Lb *l = &LB_[nlb++]; char *q = p + 10; rapikan(q); l->h = h; l->cuti = !strncmp(q, "cuti ", 5); salin(l->n, 44, q, strlen(q)); } p = e; }
}
static const Lb *libur(int h) { for (int i = 0; i < nlb; i++) if (LB_[i].h == h) return &LB_[i]; int y, m, d; ke_tgl(h, &y, &m, &d); static const struct { u8 m, d; const char *n; } T[] = {{1, 1, "Tahun Baru"}, {5, 1, "Hari Buruh Internasional"}, {6, 1, "Hari Lahir Pancasila"}, {8, 17, "Hari Kemerdekaan RI"}, {12, 25, "Hari Raya Natal"}}; static Lb t; for (int i = 0; i < 5; i++) if (T[i].m == m && T[i].d == d) { snprintf(t.n, 44, "%s", T[i].n); t.h = h; return &t; } return 0; }
