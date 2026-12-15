/* Test for function_vector attribute.  */
/* Origin: Asgari Jinia <asgarij@kpitcummins.com> */
/* { dg-do compile {target h8300*-*-*}} */
/* { dg-final { scan-assembler "jsr\t@@16:8" } } */

void foo(void) __attribute__((function_vector(16)));
void foo(void)
{

}

void bar(void)
{
    foo();
}
