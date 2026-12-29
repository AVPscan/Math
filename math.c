/* Math (C) 2026 A.Pozdnyakov GPLv3 - see LICENSE
 * E-mail: avp70ru@mail.ru
 * Данная программа является свободным программным обеспечением: вы можете
 * распространять ее и/или изменять согласно условиям Стандартной общественной
 * лицензии GNU (GPLv3).
 */

#include "math.h"

MCINIT
void FInit(anu x, anu y, an r, anu c, an a) { while(x--) { *--r = 0; }
  c = (c > y) ? y:c; while(c--) *r++ = *a++; }
void FAddr(anu y, As* r, anu c, As* a) { if ((c = (c > y) ? y:c)) { *r++ = *a;
  do *r++ = *a++; while(--c); } }

void FSWAP(an r, anu l, an a) { Mat.i = l; Mat.e = r; Mat.a = a; Mat.be = Mat.e + Mat.i;
  Mat.ae = Mat.a + Mat.i; Mat.j = *Mat.a++; *Mat.e++ = Mat.i ? *Mat.ae--:Mat.j; *Mat.be-- = Mat.j;
  Mat.i >>= 1; while(Mat.i--) { Mat.j = *Mat.a++; *Mat.e++ = *Mat.ae--; *Mat.be-- = Mat.j; } }
anu FMOV(an a, anu l, an b) { Mat.i = l; Mat.a = a; Mat.e = b; Mat.be = Mat.e;
  if (Mat.V) { Mat.ae = Mat.e + Mat.i; Mat.z = (Mat.Nim && (*Mat.ae & 128)) ? 255:0; Mat.j = Mat.i;
    while((Mat.x = *Mat.ae--) == Mat.z && Mat.i && !((*Mat.ae ^ Mat.z) & 128)) Mat.i--;
    Mat.q = Mat.i; while(Mat.q-- && !*Mat.ae--); if (Mat.i == Mat.j) {
      if (!++Mat.q && (!Mat.x || Mat.x == 128)) { Mat.e += Mat.i; Mat.i = 0; } }
    else Mat.i += (!++Mat.q && Mat.x == 128); } Mat.j = Mat.i; Mat.q = Mat.i; Mat.ae = Mat.a;
  if (a < b) { do *Mat.ae++ = *Mat.be++; while(Mat.j--); Mat.x = *--Mat.ae; } else {
    Mat.ae += Mat.i; Mat.be += Mat.i; do *Mat.ae-- = *Mat.be--; while(Mat.j--);
    Mat.x = *(Mat.ae = Mat.a + Mat.i); }
  Mat.z = (Mat.Nim && (Mat.x & 128)) ? 255:0; while(Mat.i && !*--Mat.ae) Mat.i--;
  Mat.u = (Mat.i | Mat.x) ? (Mat.Nim && !Mat.i && Mat.x == 128) ? 2:0:1; return Mat.q; }
anu FOLD(anu f, an r, anu l, an x) { Mat.r = r; Mat.y = FMOV(Mat.r, l, x);
  Mat.q = Mat.y&0xF0? Mat.y&0xC0? Mat.y&0x80? 255:127: Mat.y&0x20? 63:31: Mat.y&0x0C? Mat.y&0x08? 15:7: Mat.y&0x02? 3:Mat.y;
  Mat.ae = Mat.r + Mat.y; Mat.x = Mat.q - Mat.y; Mat.y = Mat.z; if (Mat.u) { Mat.y = *Mat.ae; *Mat.ae = 0; }
  while(Mat.x--) { *++Mat.ae = Mat.z; } *Mat.ae = Mat.u ? Mat.y:*Mat.ae; if (f) { FSwap(Mat.q, Mat.r); } return Mat.q; }
anu FCMOV(anu f, an r, anu l, an x) { if (l--) { if (f) { FSWAP(r, l, x); return FMov(l, r); } return FMOV(r, l, x); }
  return FMOV(r, Mat.lb, Mat.b); }

void FADD(an r, an a, anu l, an b) { Mat.N = l; Mat.r = r; Mat.a = a; Mat.b = b; Mat.lb = Mat.N;
  Mat.ae = Mat.a + Mat.l; Mat.u = (((Mat.x = *Mat.ae--) & 128) && Mat.Nim) ? 255:0; Mat.F = Mat.l;
  Mat.be = Mat.b + Mat.N; Mat.z = (((Mat.y = *Mat.be--) & 128) && Mat.Nim) ? 255:0; Mat.j = 0;
  if (Mat.Nim && (!(Mat.x^128)|!(Mat.y^128))) { if ((Mat.i = Mat.l)) while(!*Mat.ae-- && --Mat.i) { }
    if ((Mat.j = Mat.lb)) while(!*Mat.be-- && --Mat.j);
    Mat.j = !(Mat.i|(Mat.x^128))|!(Mat.j|(Mat.y^128)); }
  if (!Mat.V && Mat.l < Mat.N) { Mat.be = Mat.b + Mat.N;
    while(*Mat.be-- == Mat.z && Mat.N && !((*Mat.be ^ Mat.z) & 128)) { Mat.N--; }
    if (Mat.l < Mat.N) { Mat.N = Mat.l; Mat.j++; } } Mat.ae = Mat.r; Mat.be = Mat.b;
  Mat.i = (Mat.F > Mat.N) ? Mat.N:Mat.F; Mat.F -= Mat.i; Mat.N -= Mat.i; Mat.C = (Mat.C != 0);
  do { Mat.x = *Mat.a++; Mat.y = (*Mat.ae++ = Mat.x + *Mat.be++ + Mat.C);
    Mat.C = (Mat.x > Mat.y) || (Mat.C && Mat.y == Mat.x); } while(Mat.i--);
  if (Mat.N) do { Mat.x = *Mat.be++; Mat.y = (*Mat.ae++ = Mat.u + Mat.x + Mat.C);
    Mat.C = (Mat.x > Mat.y) || (Mat.C && Mat.y == Mat.x); } while(--Mat.N);
  else while(Mat.F--) { Mat.x = *Mat.a++; Mat.y = (*Mat.ae++ = Mat.x + Mat.z + Mat.C);
    Mat.C = (Mat.x > Mat.y) || (Mat.C && Mat.y == Mat.x); }
  Mat.x = --Mat.ae - Mat.r; Mat.N = (Mat.Nim && (Mat.y & 128)) ? 255:0;
  while(*Mat.ae-- == Mat.N && Mat.x && !((*Mat.ae ^ Mat.N) & 128)) { Mat.x--; } Mat.i = Mat.x;
  Mat.y = *(Mat.be = ++Mat.ae); while(Mat.i-- && !*--Mat.be) { } Mat.F = !(++Mat.i | Mat.y);
  if (Mat.Nim) { Mat.C = (Mat.u != Mat.N && !(Mat.u ^ Mat.z)) || !(Mat.i|(Mat.y^128));
    if (Mat.C && Mat.x != 255 && (Mat.V || Mat.x < Mat.l)) { Mat.x++; Mat.C--;
      Mat.N = !(Mat.i|(Mat.y^128)) ? Mat.N:~Mat.N; Mat.F = (!(Mat.i | Mat.y | Mat.N));
      *++Mat.ae = Mat.N; } if (Mat.C || Mat.j) { Mat.i = (Mat.l = Mat.V ? 0:Mat.l); Mat.F = 2;
      Mat.N = 255; Mat.C = 0; while(Mat.i--) { *Mat.r++ = 0; } *Mat.r = 128; return; } }
  Mat.C |= Mat.j; if (!Mat.V && Mat.x < Mat.l) { Mat.i = Mat.l - Mat.x;
    do *++Mat.ae = Mat.N; while(--Mat.i); return; } Mat.l = Mat.x; }

void FSUB(an r, an a, anu l, an b) { Mat.N = l; Mat.r = r; Mat.a = a; Mat.b = b; Mat.lb = Mat.N;
  Mat.ae = Mat.a + Mat.l; Mat.u = (((Mat.x = *Mat.ae--) & 128) && Mat.Nim) ? 255:0; Mat.F = Mat.l;
  Mat.be = Mat.b + Mat.N; Mat.z = (((Mat.y = *Mat.be--) & 128) && Mat.Nim) ? 255:0; Mat.j = 0;
  if (Mat.Nim && (!(Mat.x^128)|!(Mat.y^128))) { if ((Mat.i = Mat.l)) while(!*Mat.ae-- && --Mat.i) { }
    if ((Mat.j = Mat.lb)) while(!*Mat.be-- && --Mat.j);
    Mat.j = !(Mat.i|(Mat.x^128))|!(Mat.j|(Mat.y^128)); }
  if (!Mat.V && Mat.l < Mat.N) { Mat.be = Mat.b + Mat.N;
    while(*Mat.be-- == Mat.z && Mat.N && !((*Mat.be ^ Mat.z) & 128)) { Mat.N--; }
    if (Mat.l < Mat.N) { Mat.N = Mat.l; Mat.j++; } } Mat.ae = Mat.r; Mat.be = Mat.b;
  Mat.i = (Mat.F > Mat.N) ? Mat.N:Mat.F; Mat.F -= Mat.i; Mat.N -= Mat.i; Mat.C = (Mat.C != 0);
  do { Mat.x = *Mat.a++; Mat.y = (*Mat.ae++ = Mat.x - *Mat.be++ - Mat.C);
    Mat.C = (Mat.x < Mat.y) || (Mat.C && Mat.y == Mat.x); } while(Mat.i--);
  if (Mat.N) do { Mat.y = (*Mat.ae++ = Mat.u - *Mat.be++ - Mat.C);
    Mat.C = (Mat.u < Mat.y) || (Mat.C && Mat.y == Mat.u); } while(--Mat.N);
  else while(Mat.F--) { Mat.x = *Mat.a++; Mat.y = (*Mat.ae++ = Mat.x - Mat.z - Mat.C);
    Mat.C = (Mat.x < Mat.y) || (Mat.C && Mat.y == Mat.x); }
  Mat.x = --Mat.ae - Mat.r; Mat.N = (Mat.Nim && (Mat.y & 128)) ? 255:0;
  while(*Mat.ae-- == Mat.N && Mat.x && !((*Mat.ae ^ Mat.N) & 128)) { Mat.x--; } Mat.i = Mat.x;
  Mat.y = *(Mat.be = ++Mat.ae); while(Mat.i-- && !*--Mat.be) { } Mat.F = !(++Mat.i | Mat.y);
  if (Mat.Nim) { Mat.C = ((Mat.u ^ Mat.z) && (Mat.u ^ Mat.N)) || !(Mat.i|(Mat.y^128));
    if (Mat.C && Mat.x != 255 && (Mat.V || Mat.x < Mat.l)) { Mat.x++; Mat.C--;
      Mat.N = !(Mat.i|(Mat.y^128)) ? Mat.N:~Mat.N; Mat.F = (!(Mat.i | Mat.y | Mat.N));
      *++Mat.ae = Mat.N; } if (Mat.C || Mat.j) { Mat.i = (Mat.l = Mat.V ? 0:Mat.l); Mat.F = 2;
      Mat.N = 255; Mat.C = 0; while(Mat.i--) { *Mat.r++ = 0; } *Mat.r = 128; return; } }
  Mat.C |= Mat.j; if (!Mat.V && Mat.x < Mat.l) { Mat.i = Mat.l - Mat.x;
    do *++Mat.ae = Mat.N; while(--Mat.i); return; } Mat.l = Mat.x; }

void FSQR(an r, an e, anu l, an b) { Mat.e = e; Mat.l = l; Mat.r = b; Mat.le = Mat.l >> 1;
  Mat.x = *(Mat.ae = Mat.r + Mat.l); Mat.N = (Mat.Nim && (Mat.x & 128)) ? 255:0; Mat.F = 0;
  Mat.i = Mat.l; while(Mat.i-- && !*Mat.r) { Mat.r++; } if (!++Mat.i) {
    if (!Mat.x || (Mat.N && Mat.x == 128)) { Mat.F = Mat.N? 2:1; Mat.l = Mat.V? 0:Mat.l;
      Mat.i = (Mat.le = Mat.l); Mat.r = r; while(Mat.i--) { *Mat.r++ = 0; } *Mat.r = Mat.x;
      *Mat.e = 0; Mat.Ne = 0; Mat.Fe = 1; return; } } Mat.j = Mat.l - Mat.i;
  while(Mat.i-- && !(*Mat.ae--^Mat.N)) {} Mat.a = (an)Mat.H; Mat.k = ++Mat.i; if (Mat.N) {
    Mat.x = 1; do Mat.x = !(*Mat.a++ = ~*Mat.r++ + Mat.x) && Mat.x; while(Mat.k--); }
  else { do *Mat.a++ = *Mat.r++; while(Mat.k--); } Mat.k = Mat.le; Mat.r = r;
  do { *Mat.r++ = 0; *Mat.e++ = 0; } while(Mat.k--); Mat.j = (Mat.j^Mat.i) & 1;
  Mat.q = 0; Mat.k = Mat.i;  Mat.r--; Mat.e--;
  do { Mat.u = 0; Mat.o = 64; Mat.y = 8; Mat.z = 4; Mat.x = *--Mat.a;
    do { Mat.p = (Mat.u << Mat.z) | Mat.o; if (Mat.x >= Mat.p) { Mat.x -= Mat.p; Mat.u |= Mat.y; }
      Mat.y >>= 1; Mat.z--; } while (Mat.o >>= 2); *Mat.r |= Mat.j ? (Mat.u << 4) : Mat.u;
    *Mat.e |= Mat.j ? (Mat.x << 4) : Mat.x; Mat.j ^= 1; Mat.r -= Mat.j; Mat.e -= Mat.j;
  } while (Mat.k--); Mat.r += Mat.j; Mat.e += Mat.j; Mat.j = Mat.i >> 1;
  if ((Mat.Ne = Mat.N)) { Mat.k = Mat.j; Mat.x = 1; Mat.y = 1;
    do { Mat.x = !(*Mat.e++ = ~*Mat.e + Mat.x) && Mat.x;
        Mat.y = !(*Mat.r++ = ~*Mat.r + Mat.y) && Mat.y; } while (Mat.k--); }
  else { Mat.e += 1 + Mat.j; Mat.r += 1 + Mat.j; } Mat.k = Mat.e - e - 1;
  if (!Mat.V && Mat.le != Mat.k) { Mat.k = Mat.le - Mat.k;
    while(Mat.k--) { *Mat.e++ = Mat.N; *Mat.r++ = Mat.N; } }
  else { Mat.le = Mat.k; Mat.l = Mat.k; } Mat.k = Mat.l;
  while(!*--Mat.e && Mat.k) { Mat.k--; } Mat.Fe = !(Mat.k | *Mat.e); }

void FMUL(an r, an a, anu l, an b) { Mat.r = r; Mat.a = a; Mat.lb = l; Mat.b = b; Mat.be = Mat.b;
  Mat.F = Mat.l; Mat.x = *(Mat.ae = Mat.a + Mat.F); Mat.u = Mat.Nim? (Mat.x & 128)? 255:0:0;
  Mat.N = Mat.lb; Mat.y = *(Mat.e = Mat.b + Mat.N); Mat.z = Mat.Nim? (Mat.y & 128)? 255:0:0;
  while(Mat.F && !*Mat.a) { Mat.a++; Mat.F--; } while(Mat.N && !*Mat.be) { Mat.be++; Mat.N--; }
  Mat.i = Mat.l - Mat.F; Mat.j = Mat.lb - Mat.N;
  Mat.k = Mat.i + Mat.j; Mat.q = !Mat.F? !Mat.x? 1:(Mat.u && Mat.x == 128)? 2:0:0;
  Mat.q = (Mat.q == 1)? 1: !Mat.N? !Mat.y? 1:(Mat.z && Mat.y == 128)? 2:Mat.q:Mat.q;
  Mat.y = Mat.V? 255:Mat.l; Mat.q = (Mat.q != 1 && (Mat.k < Mat.i || Mat.k > Mat.y))? 2:Mat.q;
  if (!Mat.q) {
    while(Mat.F && !(*Mat.ae--^Mat.u)) { Mat.F--; } while(Mat.N && !(*Mat.e--^Mat.z)) { Mat.N--; }
    Mat.ae = (an)Mat.H; Mat.e = (an)Mat.L;
    if (Mat.F < Mat.N) { Mat.x = Mat.N; Mat.N = Mat.F; Mat.F = Mat.x;
      if (Mat.z) { Mat.y = 1; do Mat.y = !(*Mat.ae++ = ~*Mat.be++ + Mat.y) && Mat.y; while(Mat.x--); }
      else { do *Mat.ae++ = *Mat.be++; while(Mat.x--); } Mat.x = Mat.N;
      if (Mat.u) { Mat.y = 1; do Mat.y = !(*Mat.e++ = ~*Mat.a++ + Mat.y) && Mat.y; while(Mat.x--); }
      else do *Mat.e++ = *Mat.a++; while(Mat.x--); }
    else { Mat.x = Mat.F;
      if (Mat.u) { Mat.y = 1; do Mat.y = !(*Mat.ae++ = ~*Mat.a++ + Mat.y) && Mat.y; while(Mat.x--); }
      else { do *Mat.ae++ = *Mat.a++; while(Mat.x--); } Mat.x = Mat.N;
      if (Mat.z) { Mat.y = 1; do Mat.y = !(*Mat.e++ = ~*Mat.be++ + Mat.y) && Mat.y; while(Mat.x--); }
      else do *Mat.e++ = *Mat.be++; while(Mat.x--); }
    *Mat.e = 0; Mat.ae = Mat.r; *Mat.ae = (Mat.C != 0); Mat.C = 0;
    while(Mat.k--) { *++Mat.ae = 0; } Mat.e = Mat.ae; Mat.p = (Mat.V ? 255 : Mat.l) - (Mat.e - Mat.r);
    Mat.x = Mat.F + Mat.N; Mat.o = (Mat.x < Mat.F || Mat.x > Mat.p) ? 1 : 0; Mat.u ^= Mat.z; Mat.z = 0;
    if (!(Mat.o && Mat.Nim)) { Mat.o = 0; if (Mat.F > Mat.p) { Mat.F = Mat.p; Mat.o = 1; }
      if (Mat.N > Mat.p) { Mat.N = Mat.p; Mat.o = 1; } Mat.N += (Mat.V && Mat.N < Mat.p) ? 1 : 0;
      Mat.x = (Mat.F + Mat.N > Mat.p || Mat.F + Mat.N < Mat.F) ? Mat.p : (Mat.F + Mat.N);
      while(Mat.x--) { *++Mat.ae = 0; } Mat.ae = (an)Mat.H; Mat.e--;
      do { Mat.e++; if ((Mat.i = *Mat.ae++)) { Mat.a = (an)Mat.S; Mat.be = (an)Mat.L; Mat.j = Mat.N;
          do *Mat.a++ = *Mat.be++; while(Mat.j--);
          do { Mat.be = (an)Mat.S; Mat.j = Mat.N; Mat.q = 0;
            if (!(Mat.i & 1)) do { Mat.k = *Mat.be; *Mat.be++ = (Mat.k << 1)|Mat.q; Mat.q = (Mat.k & 128)? 1:0; } while(Mat.j--);
            else { Mat.a = Mat.e; Mat.C = 0; do { Mat.k = *Mat.be; Mat.x = *Mat.a; Mat.y = (*Mat.a++ = Mat.x + Mat.k + Mat.C);
              Mat.C = (Mat.x > Mat.y)||(Mat.C && Mat.x == Mat.y); *Mat.be++ = (Mat.k << 1)|Mat.q;
              Mat.q = (Mat.k & 128)? 1:0; } while(Mat.j--); } Mat.z |= Mat.C | Mat.q;
          } while((Mat.i >>= 1)); } Mat.N -= ((Mat.N >= Mat.p--) && Mat.N); } while(Mat.F--);
      Mat.e += Mat.N; Mat.z |= Mat.o; Mat.F = 0; Mat.o = Mat.l; Mat.l = Mat.e - Mat.r;
      if ((Mat.N = Mat.u)) { Mat.j = Mat.l; Mat.ae = Mat.r; Mat.y = 1;
        do { Mat.y = !(*Mat.ae = ~*Mat.ae + Mat.y) && Mat.y; Mat.ae++; } while(Mat.j--); }
      if (!Mat.z) { while(!(*Mat.e--^Mat.N) && Mat.l && (Mat.Nim? !((*Mat.e ^ Mat.N)&128):1)) { Mat.l--; }
        if (*++Mat.e == 128) { Mat.be = Mat.e; Mat.j = Mat.l; while(Mat.j-- && !*--Mat.e) { }
          if (!++Mat.j) { if (Mat.l == (Mat.V ? 255 : Mat.o) || !Mat.Nim) { if (Mat.Nim) Mat.z = 1; }
            else if (Mat.Nim) { Mat.l++; *++Mat.be = Mat.N; } } }
        if (!Mat.z) { if (!Mat.V) { while(Mat.l < Mat.o) { Mat.r[++Mat.l] = Mat.N; } } return; } }
      if (!Mat.Nim && !Mat.V) { Mat.l = Mat.o; Mat.C = 1; return; } } Mat.q = 2; }
  Mat.F = (Mat.C = (!Mat.Nim && Mat.q == 2)) ? 1:Mat.q; Mat.N = (Mat.F == 2)? 255:0;
  Mat.l = Mat.V ? 0:Mat.l; Mat.i = Mat.l; while(Mat.i--) *Mat.r++ = 0; *Mat.r = Mat.N&128; }

void FDIV(an r, an e, an a, anu l, an b) { Mat.r = r; Mat.e = e; FTST(a, l, b); Mat.le = Mat.lb; }

void FCADD(an r, an a, anu l, an c) { if (l--) return FADD(r, a, l, c); return FADD(r, a, Mat.lb, Mat.b); }
void FCSUB(an r, an a, anu l, an c) { if (l--) return FSUB(r, a, l, c); return FSUB(r, a, Mat.lb, Mat.b); }
void FCSQR(an r, an e, anu l, an c) { if (l--) return FSQR(r, e, l, c); return FSQR(r, e, Mat.lb, Mat.b); }
void FCMUL(an r, an a, anu l, an c) { if (l--) return FMUL(r, a, l, c); return FMUL(r, a, Mat.lb, Mat.b); }
void FCDIV(an r, an e, an a, anu l, an c) { if (l--) return FDIV(r, e, a, l, c); return FDIV(r, e, a, Mat.lb, Mat.b); }

void FTST(an a, anu l, an b) { Mat.i = Mat.l; Mat.lb = l; Mat.a = a; Mat.b = b;
  Mat.u = ((*(Mat.ae = Mat.a + Mat.i) & 128) && Mat.Nim)? 255:0; Mat.j = Mat.lb;
  Mat.TN = (Mat.z = ((*(Mat.be = Mat.b + Mat.j) & 128) && Mat.Nim)? 255:0) != 0; Mat.TF = 0;
  if (Mat.Nim && (*Mat.ae == 128 || *Mat.be == 128)) { Mat.k = Mat.i; while(Mat.k-- && !*Mat.a++) { }
    Mat.x = Mat.j; Mat.a = Mat.b; while(Mat.x-- && !*Mat.a++) { } if (!++Mat.k && *Mat.ae == 128) {
      Mat.k = 1; if (!++Mat.x && *Mat.be == 128) { Mat.k = 3; Mat.TF++; Mat.TN = 0; } return; }
    if (!++Mat.x && *Mat.be == 128) { Mat.k = 2; Mat.TN = !Mat.u; return; } } Mat.k = 0;
  while(*Mat.ae-- == Mat.u && Mat.i && !((*Mat.ae ^ Mat.u) & 128)) { Mat.i--; }
  while(*Mat.be-- == Mat.z && Mat.j && !((*Mat.be ^ Mat.z) & 128)) { Mat.j--; }
  if (Mat.u ^ Mat.z) { Mat.TN = !Mat.z; return; }
  if (Mat.i ^ Mat.j) { Mat.TN = Mat.u? (Mat.j < Mat.i):(Mat.i < Mat.j); return; }
  Mat.ae++; Mat.be++; while((*Mat.ae-- == *Mat.be--) && Mat.i--);
  if (++Mat.i) { Mat.TN = *++Mat.be > *++Mat.ae; return; } Mat.TF++; Mat.TN = 0; }
void FCTST(an a, anu l, an c) { if (l--) return FTST(a, l, c); return FTST(a, Mat.lb, Mat.b); }
void FCGE(an a, anu l, an c) { if (l--) { Mat.r = c; do { Mat.y = (Mat.l > l) ? l:Mat.l;
      FTST(a, Mat.y, Mat.r); Mat.r += 1 + Mat.y; l -= Mat.y; Mat.q = !Mat.TN; if (!l--) break;
      Mat.y = (Mat.l > l) ? l:Mat.l; FTST(a, Mat.y, Mat.r); Mat.r += 1 + Mat.y;
      l -= Mat.y; Mat.q = !(Mat.q && (Mat.TN | Mat.TF)); } while(l-- && Mat.q); Mat.TN = Mat.q; return; }
  FTST(a, Mat.lb, Mat.b); Mat.TN = !Mat.TN; }
void FCEQ(an a, anu l, an c) { if (l--) { Mat.r = c; Mat.q = l;
    do { Mat.y = (Mat.l > Mat.q) ? Mat.q:Mat.l; FTST(a, Mat.y, Mat.r); Mat.r += 1 + Mat.y;
      Mat.q -= Mat.y; } while(Mat.q-- && !Mat.TF); return; } FTST(a, Mat.lb, Mat.b); }

void FGBR(an r, anu l, an a) { Mat.r = r; Mat.l = 2; Mat.a = Mat.r; Mat.y = *a; Mat.x = (Mat.Nim&&(*(a+l)&128));
  Mat.z = Mat.y&128? 127-(Mat.y&127):Mat.y; *Mat.a++ = (Mat.x ? ~Mat.z+1:Mat.z)^128;
  Mat.x = (Mat.z = Mat.y + 170)<Mat.y? !Mat.x:Mat.x; Mat.y = Mat.z&128? 127-(Mat.z&127):Mat.z;
  *Mat.a++ = (Mat.x ? ~Mat.y+1:Mat.y)^128; Mat.x = (Mat.y = Mat.z + 172)<Mat.z? !Mat.x:Mat.x;
  Mat.z = Mat.y&128? 127-(Mat.y&127):Mat.y; *Mat.a = (Mat.x ? ~Mat.z+1:Mat.z)^128; }
void FCGBR(an r, anu l, an c) { if (l--) return FGBR(r, l, c); return FGBR(r, Mat.lb, Mat.b); }

void UTFinfoTile(anu l, an s) {
  if (!l || ((*s & 0xE0) == 0xC0 && l < 2) || ((*s & 0xF0) == 0xE0 && l < 3) ||
      ((*s & 0xF8) == 0xF0 && l < 4)) { Mat.p = 0xC0; return; } UTFinfo(s); }
void UTFinfo(an s) { Mat.r = (an)Mat.S; *Mat.r++ = (Mat.o = *s); *Mat.r++ = 0; *Mat.r++ = 0; *Mat.r = 0;
  Mat.r = (an)Mat.S; if (Mat.o < 0x80) Mat.p = 0;
  else { Mat.p = ((Mat.o & 0xF8) == 0xF0) ? 3 : ((Mat.o & 0xF0) == 0xE0) ? 2 : ((Mat.o & 0xE0) == 0xC0) ? 1 : 0;
  if (!Mat.p || (*(s + 1) & 0xC0) != 0x80 || (Mat.p > 1 && (*(s + 2) & 0xC0) != 0x80) ||
      (Mat.p > 2 && (*(s + 3) & 0xC0) != 0x80)) { Mat.p |= 128; return; } Mat.o &= 0x3F >> Mat.p; s += Mat.p;
    if (Mat.p == 1) { *Mat.r++ = (Mat.o << 6) | (*s & 0x3F); *Mat.r = Mat.o >> 2; }
    else if (Mat.p == 2) { *Mat.r = *s-- & 0x3F; *Mat.r++ |= *s << 6;
      *Mat.r = (*s & 0x3F) >> 2; *Mat.r++ |= Mat.o << 4; *Mat.r = Mat.o >> 4; }
    else { *Mat.r = *s-- & 0x3F; *Mat.r++ |= *s << 6;
      *Mat.r = (*s-- & 0x3F) >> 2; *Mat.r++ |= *s << 4; *Mat.r = ((*s & 0x3F) >> 4) | (Mat.o << 2); }
    Mat.r = (an)Mat.S; } Mat.o = Mat.l; Mat.l = 3;
  if (FGe(Mat.r, 0,0,0,0, 31,0,0,0, 127,0,0,0, 159,0,0,0)) Mat.p |= 32;
  else if (Flt(Mat.r, 0,1,0,0)) Mat.p |= 4;
  else if (FGe(Mat.r, 0,3,0,0, 111,3,0,0)) Mat.p &= 0xF3;
  else if (Flt(Mat.r, 144,5,0,0)) Mat.p |= 4; else {
    if (FGe(Mat.r, 144,5,0,0, 255,8,0,0)) Mat.p |= 16;
    if (((Mat.p & 3) == 2 && FGe(Mat.r, 0,0,0,0, 255,7,0,0, 0,216,0,0, 255,223,0,0)) ||
        ((Mat.p & 3) == 3 && FGe(Mat.r, 0,0,0,0, 255,255,0,0, 0,0,17,0))) Mat.p |= 128;
    else if (FGe(Mat.r, 192,29,0,0, 255,29,0,0, 11,32,0,0, 15,32,0,0, 208,32,0,0, 255,32,0,0,
                 0,254,0,0, 15,254,0,0, 32,254,0,0, 47,254,0,0, 0,1,14,0, 239,1,14,0)) Mat.p &= 0xF3;
    else if (FGe(Mat.r, 0,17,0,0, 95,17,0,0, 41,35,0,0, 42,35,0,0, 128,46,0,0, 62,48,0,0, 64,48,0,0, 207,164,0,0,
                 0,172,0,0, 163,215,0,0, 0,249,0,0, 255,250,0,0, 16,254,0,0, 25,254,0,0, 48,254,0,0, 111,254,0,0,
                 0,255,0,0, 96,255,0,0, 224,255,0,0, 230,255,0,0, 0,243,1,0)) Mat.p |= 8;
    else Mat.p |= 4; } Mat.l = Mat.o; }
