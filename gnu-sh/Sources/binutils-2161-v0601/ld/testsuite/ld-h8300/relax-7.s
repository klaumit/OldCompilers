; Relaxation is possible from @(d:32,ERx) to @(d:16,ERx) for following instructions
; ldc.w @(d:32,ERs),exr
; ldc.w @(d:32,ERs),ccr
; stc.w exr,@(d:32,ERd)
; stc.w ccr,@(d:32,ERd)
	.h8300s
	.globl	_start
;
; Relaxation of @(d:32,ERx)
;
_start:
	ldc @(s6:32,er5),exr
	stc exr, @(s6:32,er4)
	ldc @(s7:32,er3),ccr
	stc ccr, @(s7:32,er1)
	ldc @(s10:32,er2),ccr
	stc ccr, @(s10:32,er4)
	.equ	s6,0xffff7fff
	.equ	s7,0xffff8000
	.equ	s10,0xffffffff
	.end
