/* { dg-options "-fstrict-volatile-bitfields" } */
#include <stdio.h>
#include <string.h>

typedef unsigned char  QI __attribute__((mode(QI)));
typedef unsigned short HI __attribute__((mode(HI)));
typedef unsigned int   SI __attribute__((mode(SI)));

#define U(AT) volatile struct __attribute((bit_order(AT))) { SI a:3; SI b:3; } t1_##AT = { 3, 5 };
U(native)
U(lsb)
U(msb)
U(swapped)
QI t1_bytes_lsb [] = { 0x2b, 0x00, 0x00, 0x00 };
QI t1_bytes_msb [] = { 0x00, 0x00, 0x00, 0x74 };

#undef U
#define U(AT) volatile struct __attribute((bit_order(AT))) { QI a:3; QI b:3; } t2_##AT = { 3, 5 };
U(native)
U(lsb)
U(msb)
U(swapped)
QI t2_bytes_lsb [] = { 0x2b };
QI t2_bytes_msb [] = { 0x74 };

#undef U
#define U(AT) volatile struct __attribute((bit_order(AT))) { QI a:5; QI b:5; } t3_##AT = { 31, 17 };
U(native)
U(lsb)
U(msb)
U(swapped)
QI t3_bytes_lsb [] = { 0x1f, 0x11 };
QI t3_bytes_msb [] = { 0xf8, 0x88 };

#undef U
#define U(AT) volatile struct __attribute((bit_order(AT))) { SI a:8; SI b:8; } t4_##AT = { 0x12, 0x78 };
U(native)
U(lsb)
U(msb)
U(swapped)
QI t4_bytes_lsb [] = { 0x12, 0x78, 0x00, 0x00 };
QI t4_bytes_msb [] = { 0x00, 0x00, 0x78, 0x12 };

#undef U
#define U(AT) volatile struct __attribute((bit_order(AT))) { SI a:16; SI b:8; } t5_##AT = { 0x1212, 0x78 };
U(native)
U(lsb)
U(msb)
U(swapped)
QI t5_bytes_lsb [] = { 0x12, 0x12, 0x78, 0x00 };
QI t5_bytes_msb [] = { 0x00, 0x78, 0x12, 0x12 };

#undef U
#define U(AT) volatile struct __attribute((bit_order(AT))) { HI a:4; QI b:4; } t6_##AT = { 5, 5 };
U(native)
U(lsb)
U(msb)
U(swapped)
QI t6_bytes_lsb [] = { 0x05, 0x00, 0x05 };
QI t6_bytes_msb [] = { 0x00, 0x50, 0x50 };

static int be;
static int printed_be = 0;

static void
dump_bytes (QI *b, int s, char *prefix)
{
  int bit, i;
  printf("%s:", prefix);
  for (i=0; i<s; i++)
    {
      QI byte = b[i];
      putchar(' ');
      for (bit=7; bit>=0; bit--)
	putchar((byte & (1<<bit)) ? '1' : '0');
    }
  putchar('\n');
}

static int
verify_bytes (int line, QI *st, QI *by, int sz, char *name, char *attr)
{
  int i, b;

  if (memcmp (st, by, sz) == 0)
    return 0;

  if (!printed_be)
    {
      if (be)
	printf("target is big endian (msb first)\n");
      else
	printf("target is little endian (lsb first)\n");
      printed_be = 1;
    }
  printf("byte mismatch at line %d (%s %s):\n", line, name, attr);
  dump_bytes (st, sz, "struct");
  dump_bytes (by, sz, "expect");
  return 1;
}

#define V1(N,AT,B) if (verify_bytes(__LINE__, (QI *)&N##_##AT, N##_bytes_##B, sizeof(N##_##AT), #N, #AT)) {  \
  typeof(N##_##AT) tmp;							\
  memset ((void *)&tmp, 0, sizeof(tmp)); tmp.a = ~0; dump_bytes((QI *)&tmp, sizeof(tmp), "tmp.a "); \
  memset ((void *)&tmp, 0, sizeof(tmp)); tmp.b = ~0; dump_bytes((QI *)&tmp, sizeof(tmp), "tmp.b "); \
  rv ++; }


main()
{
  int rv = 0;
  union {
    long l;
    char c;
  } lc;

  lc.l = 1;
  if (lc.c == 1)
    be = 0;
  else
    be = 1;

#define V(n)						  \
  if (be) { V1(n, native, msb) }			  \
  else    { V1(n, native, lsb) }			  \
  if (be) { V1(n, swapped, lsb) }			  \
  else    { V1(n, swapped, msb) }			  \
  V1(n, lsb, lsb)					  \
  V1(n, msb, msb)

  V(t1);
  V(t2);
  V(t3);
  V(t4);
  V(t5);
  V(t6);

  return rv;
}
