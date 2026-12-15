; Relaxation is possible from @(d:32,ERx) to @(d:16,ERx) for following instructions
; mov.b/w/l @(d:32,ERs),Rd/ERd
; mov.b/w/l Rs/ERs,@(d:32,ERd)
        .h8300s
        .globl  _start
;
; Relaxation of @(d:32,ERx)
;
_start:
        mov.b @(s6:32,er4),r5l
        mov.b r3h, @(s6:32,er1)
        mov.w @(s6:32,er3),r5
        mov.w r2,@(s6:32,er1)
        mov.l @(s6:32,er6),er4
        mov.l er0,@(s6:32,er3)
        nop
        mov.b @(s7:32,er4),r5l
        mov.b r3h, @(s7:32,er1)
        mov.w @(s7:32,er3),r5
        mov.w r2,@(s7:32,er1)
        mov.l @(s7:32,er6),er4
        mov.l er0,@(s7:32,er3)
        nop
        mov.b @(s10:32,er4),r5l
        mov.b r3h, @(s10:32,er1)
        mov.w @(s10:32,er3),r5
        mov.w r2,@(s10:32,er1)
        mov.l @(s10:32,er6),er4
        mov.l er0,@(s10:32,er3)

        .equ    s6,0xffff7fff
        .equ    s7,0xffff8000
        .equ    s10,0xffffffff
        .end
