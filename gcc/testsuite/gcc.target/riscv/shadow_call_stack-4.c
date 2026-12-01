/* { dg-do compile } */
/* { dg-options "-fsanitize=shadow-call-stack -msave-restore -fomit-frame-pointer" } */
/* { dg-skip-if "" { *-*-* } {"-O0" "-O1" "-O2" "-O3" "-Og" "-Oz" "-flto"} } */
/* { dg-final { check-function-bodies "**" "" } } */

void f2 (int a);
/*
**f1:
**	addi	gp,gp,[48]
**...
**	s[wd]	ra,-[48]\(gp\)
**...
**	call	t0,__riscv_save_[0-9]+
**...
**	call	f2
**...
**	l[wd]	ra,-[48]\(gp\)
**...
**	addi	gp,gp,-[48]
**	jr	ra
*/
int f1 (int a) { f2 (a); asm volatile ("":::"ra"); return a; }

/* { dg-final { scan-assembler-not "__riscv_restore" } } */
