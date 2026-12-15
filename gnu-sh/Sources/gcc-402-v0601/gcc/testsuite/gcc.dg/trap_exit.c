/* Test for trap_exit attributes.  */
/* Origin: Asgari Jinia <asgarij@kpitcummins.com> */
/* { dg-do compile {target sh*-*-*}} */
/* { dg-options "-O2 -S" } */
/* { dg-final { scan-assembler "trapa #32" } } */
/* { dg-final { scan-assembler "trapa #33" } } */
void foo(void) __attribute__((interrupt_handler,trap_exit(32)));
void foo(void)
{

}

#pragma interrupt
void bar(void) __attribute__ ((trap_exit(33)));
void bar(void)
{

}
