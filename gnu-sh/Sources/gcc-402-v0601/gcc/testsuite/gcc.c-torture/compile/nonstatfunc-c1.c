/* { dg-do compile} */
struct A {};

typedef void (A::*ftype)();/* { dg-error "parse error before ':' token" }*/
