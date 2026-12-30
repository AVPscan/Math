/* Math (C) 2026 A.Pozdnyakov GPLv3 - see LICENSE
 * E-mail: avp70ru@mail.ru
 * Данная программа является свободным программным обеспечением: вы можете
 * распространять ее и/или изменять согласно условиям Стандартной общественной
 * лицензии GNU (GPLv3).
 */

#include <stdio.h>
#include "math.h"

#define Obe    0    // вывод на экран {0} little endian, иначе big endian
#define NoSign 0    // беззнаковое представление
#define Sign   1    // знаковое представление
#define MatV   1    // возможность увеличения разрядности
#define m      128  // максимальное число атомов в числах

anu la,lb;
void Num(anu s, an a) { anu ns,t[m]; if (s > 7) printf(" %d|? ", s + 1);
  else { printf("(%d|%d) ", s + 1, (ns = FOLD(Obe, (an)t, s, a)) + 1); a = (an)t;
    if (Mat.u == 2) printf("inf "); else {
      if (Mat.Nim) { if (ns > 3) printf("%lld ", (long long)*(int64_t*)a); else if (ns > 1) printf("%d ", *(int32_t*)a);
        else if (ns) printf("%d ", *(int16_t*)a); else printf("%d ", *(int8_t*)a); }
      else { if (ns > 3) printf("%llu ", (unsigned long long)*(uint64_t*)a); else if (ns > 1) printf("%u ", *(uint32_t*)a);
        else if (ns) printf("%u ", *(uint16_t*)a); else printf("%u ", *(uint8_t*)a); } } } }
void Show(char s) { Flong(Mat.lb,la); Mat.C = 0; if (s == '+') FAdd(Mat.R, Mat.A); else if (s == '-') FSub(Mat.R, Mat.A);
  else if (s == '*') FMul(Mat.R, Mat.A); else if (s == '/') FDiv(Mat.R, Mat.E, Mat.A); else if (s == '?') Ftst(Mat.A);
  else if (s == '0') FGBR(Mat.R, la, Mat.A); else if (s == '1') Fgbr(Mat.R);  else if (s == '2') FSQR(Mat.R, Mat.E, la, Mat.A); else Ftst(Mat.A, 127);
  if (s == '?' || s == 'c') printf(" %c ", Mat.TF ? 'Z':Mat.TN ? '-':'+'); else printf("%c%c ", Mat.C ? 'C':' ', Mat.F ? Mat.N ? 'I':'Z':Mat.N ? '-':'+');
  if (s == '0' || s == '1') { printf("GBR "); if (s == '0') Num(la, Mat.A); else Num(Mat.lb, Mat.b); }
  else { Num(la, Mat.A); if (s == '?' || s == 'c') printf("%c ", Mat.TF ? '=':Mat.TN ? '<':'>');
    else { if (s == 'c') printf("? "); else if (s != '2') printf("%c ", s); } if (s != '2') Num(Mat.lb, Mat.b); }
  if (s < '?') { printf("= "); Num(Mat.l, Mat.R); }
  if (s == '/' || s == '2') { printf("  %c ", Mat.Fe ? (Mat.Ne ? 'I':'Z') : (Mat.Ne ? '-':'+')); Num(Mat.le, Mat.E); } printf("\n"); }
void Test(void) { Faddr((As)Mat.B); Flong(lb,la); anu t,i = 2;
  printf("%c%c A B\n",Mat.Nim ? 'N':' ', Mat.V ? 'V':' '); Show('+'); Show('-'); Show('*'); /*Show('/');*/ Show('?');
  printf("   A ? Const\n"); Show('c'); while(i--) { t = *Mat.b; *Mat.b = ++t; Show('?'); } printf("   SQRT\n"); Show('2');
  printf("   A,B ? Array\n %c FLt ", FLt(Mat.A, 3,0,10,0,1,3) ? '+':'-'); Num(la, Mat.A);
  printf(" 3,0,10,0,1,3\n %c FGe ", FGe(Mat.B, -10,-1,-1,-1,0,3) ? '+':'-'); Num(lb, Mat.B);
  printf(" -10,-1,-1,-1,0,3\n %c FEq ", FEq(Mat.A, 2,0,-2,-1,5,1,0,4) ? '+':'-'); Num(la, Mat.A);
  printf(" 2,0,-2,-1,5,1,0,4\n %c FNe ", FNe(Mat.B, 2,0,-2,-1,5,1,0,4) ? '+':'-'); Num(lb, Mat.B);
  printf(" 2,0,-2,-1,5,1,0,4\n   Angle (A,Mat.b)\n"); Show('0'); Show('1'); }

int main(void) { anu a[m],b[m],e[m],r[m+m]; Faddr((As)b, (As)a, (As)r, (As)e); Fini(NoSign,MatV); la = FBMov(Mat.A, -30,-1,-1);
  lb = FLMov(Mat.B, 0,20); Test(); Fset(Sign,MatV); la = FMov(la, Mat.A); lb = FMov(lb, Mat.B); Test(); return 0; }
