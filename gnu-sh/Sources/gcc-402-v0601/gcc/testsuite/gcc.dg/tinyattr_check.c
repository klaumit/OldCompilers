/* {dg-do compile target {h8300-*-*}} */
/* {dg-options {"-fdata-sections"} } */

const long testVar __attribute__((tiny_data)) = 5;
long cVat __attribute__((tiny_data));
long datac __attribute__((tiny_data)) = 5;

int main ()
{
	return 1;
}

/* { dg-final { scan-assembler ".tinyrodata."} } */
/* { dg-final { scan-assembler ".tinydata."} } */
/* { dg-final { scan-assembler ".tinybss."} } */

