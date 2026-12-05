; ---------------------------------------------------------------------
; LUNAR FRONTIER self-booting loader (track 0, sector 0)
;
; The Disk II boot ROM loads this sector to $0800 and jumps to $0801.
; We then reuse the ROM's own sector reader at $Cn5C to pull the game
; into memory one sector at a time.  The ROM reader matches the address
; field against both $3D (sector) and $41 (track), so after stepping the
; head we must bump $41 or the ROM spins forever looking for track 0.
;
; After each sector the ROM jumps back to $0801 (because $3D >= $0800),
; so `entry` is a small state machine.
;
; Disk layout written by tools/mkdisk.py:
;   track 0, physical sector 0      this loader
;   then physical order 0,2,4..14,1,3..15 per track (2:1 interleave),
;   starting at track 0 index 1, holding the program image.
; ---------------------------------------------------------------------
        .setcpu "6502"

SLOT16  = $2B           ; slot * 16, left by the boot ROM
SECTOR  = $3D           ; sector the ROM should read next
TRACK   = $41           ; track the ROM expects in the address field
BUFLO   = $26
BUFHI   = $27
WAIT    = $FCA8         ; monitor delay routine
TEXT12  = $0628         ; text screen, line 12

        .segment "BOOT"

        .byte   1               ; ROM: load one sector

entry:  lda     state
        bne     next
        inc     state

        lda     SLOT16
        sta     slot
        lsr     a
        lsr     a
        lsr     a
        lsr     a
        ora     #$C0
        sta     rdjmp+2         ; JMP $Cn5C

        ldx     #0              ; "LOADING" banner
@msg:   lda     banner,x
        beq     @msgdone
        ora     #$80
        sta     TEXT12+6,x
        inx
        bne     @msg
@msgdone:
        lda     #0
        sta     TRACK
        lda     loadpg
        sta     dest
        ldy     #1              ; index 0 on track 0 is this sector
        bne     read

next:   inc     dest
        dec     nsect
        beq     done
        ldy     secidx
        iny
        cpy     #16
        bne     read
        jsr     nexttrk
        inc     TRACK
        ldy     #0

read:   sty     secidx
        lda     order,y
        sta     SECTOR
        lda     dest
        sta     BUFHI
        lda     #0
        sta     BUFLO
        ldx     slot
rdjmp:  jmp     $C65C           ; high byte patched for the boot slot

; step the head out one full track (two half-tracks)
nexttrk:
        jsr     halfstep
halfstep:
        lda     phase
        and     #3
        asl     a
        ora     slot
        sta     oldoff
        inc     phase
        lda     phase
        and     #3
        asl     a
        ora     slot
        tax
        lda     $C081,x         ; energise next phase
        lda     #$56
        jsr     WAIT
        ldx     oldoff
        lda     $C080,x         ; release previous phase
        lda     #$56
        jmp     WAIT

done:   ldx     slot
        lda     $C088,x         ; motor off
        lda     #$00            ; no ProDOS: give cc65 HIMEM = $BF00
        sta     $BF00
        sta     $73
        lda     #$BF
        sta     $74
        jmp     (loadaddr)

order:  .byte   $00,$02,$04,$06,$08,$0A,$0C,$0E
        .byte   $01,$03,$05,$07,$09,$0B,$0D,$0F

banner: .byte   "LUNAR FRONTIER  LOADING...",0

slot:   .byte   0
dest:   .byte   0
secidx: .byte   0
phase:  .byte   0
oldoff: .byte   0

; ---- fixed tail, patched by tools/mkdisk.py -------------------------
        .segment "TAIL"
loadaddr: .word $0C00           ; $08FA  entry point
loadpg: .byte   $0C             ; $08FC  first page to load
nsect:  .byte   0               ; $08FD  number of program sectors
state:  .byte   0               ; $08FE
        .byte   0               ; $08FF
