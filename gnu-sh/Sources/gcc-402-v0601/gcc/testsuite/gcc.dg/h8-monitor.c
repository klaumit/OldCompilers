/* { dg-do compile { target "h8300*-*-*" } } */
/* { dg-options "-mno-exr" } */
/* { dg-final { scan-assembler-not "stc\texr,@-er7"  } } */

/*The test case will check the "EXR" register is not saved on specifying the option "-mno-exr".*/ 
extern int x;
int my_monitor(void) __attribute__((monitor));
int my_monitor (void)

{

  x++;

  return x;

}




