/* {dg-do compile}*/
/* { dg-options "-O2" } */
extern __inline int
foo (const char *__s, char __reject)
{
	  return __builtin_strchr (__s, __reject) != ((void *)0);
}

extern char *bar (__const char *__s, int __c);
extern __typeof (bar) strchr __asm__ ("bar");
