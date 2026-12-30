/* dibuat otomatis oleh tools/aset.py */
#pragma once
#include "gfx.h"
enum { F_R13, F_B13, F_R11, F_P16, F_P44, F_N };
#define TEX_N 2
typedef struct { u16 cp, x, y; u8 w, h; s8 l, t; u8 adv, pg; } Gl;
typedef struct { u16 g0, n; } Fo;
extern const Tex TX[TEX_N], TI; extern const Gl GL[]; extern const Fo FO[F_N]; extern const unsigned char KATA[];
enum { IC_CEK, IC_BULAT, IC_BULATF, IC_BINTANG, IC_ULANG, IC_JAM, IC_KAL, IC_CATAT, IC_SURYA, IC_DAFTAR, IC_SEMAT, IC_SAMPAH, IC_TAMBAH, IC_SHIFT, IC_SHIFTF, IC_ENTER, IC_HAPUS, IC_SPASI, IC_TEMA, IC_INFO, IC_PENA, IC_LABEL, IC_BX, IC_BO, IC_BS, IC_BT, IC_KIRI, IC_KANAN, IC_TITIK, IC_D3, IC_D4, IC_D6, IC_D8, IC_D11, IC_N };
static const unsigned char IC_R[IC_N][4] = {
  {0,0,16,16},
  {17,0,16,16},
  {34,0,16,16},
  {51,0,16,16},
  {68,0,16,16},
  {85,0,16,16},
  {102,0,16,16},
  {0,17,16,16},
  {17,17,16,16},
  {34,17,16,16},
  {51,17,16,16},
  {68,17,16,16},
  {85,17,16,16},
  {102,17,16,16},
  {0,34,16,16},
  {17,34,16,16},
  {34,34,16,16},
  {51,34,16,16},
  {68,34,16,16},
  {85,34,16,16},
  {102,34,16,16},
  {0,51,16,16},
  {17,51,14,14},
  {32,51,14,14},
  {47,51,14,14},
  {62,51,14,14},
  {77,51,8,12},
  {86,51,8,12},
  {95,51,6,6},
  {102,51,6,6},
  {109,51,8,8},
  {0,68,12,12},
  {13,68,16,16},
  {30,68,22,22},
};
