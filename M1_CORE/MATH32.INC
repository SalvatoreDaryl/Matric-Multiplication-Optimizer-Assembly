; ============================================================================
;  RESET_COUNTERS
; ============================================================================
RESET_COUNTERS:
    mov word [mult_lo], 0
    mov word [mult_hi], 0
    mov word [add_lo], 0
    mov word [add_hi], 0
    mov word [sub_lo], 0
    mov word [sub_hi], 0
    mov byte [overflow_flag], 0
    ret

INC_MULT:
    add word [mult_lo], 1
    adc word [mult_hi], 0
    ret

INC_ADD:
    add word [add_lo], 1
    adc word [add_hi], 0
    ret

INC_SUB:
    add word [sub_lo], 1
    adc word [sub_hi], 0
    ret

; ============================================================================
;  CLEAR_RESULT_C
; ============================================================================
CLEAR_RESULT_C:
    push ax
    push cx
    push di
    mov di, mat_c
    mov cx, MAX_ELEMS * 2      ; 64 dwords = 128 words
    xor ax, ax
    rep stosw
    pop di
    pop cx
    pop ax
    ret

; ============================================================================
;  ADD32_CHECK  (adds BX:CX into DX:AX, sets overflow_flag on signed overflow)
; ============================================================================
ADD32_CHECK:
    push si
    push di
    mov si, dx                 ; save sign of op1
    mov di, bx                 ; save sign of op2
    add ax, cx
    adc dx, bx
    ; Signed overflow if sign(op1) == sign(op2) and sign(res) != sign(op1)
    push ax
    mov ax, si
    xor ax, di
    js .no_ovf                 ; different signs -> cannot overflow
    mov ax, si
    xor ax, dx
    jns .no_ovf                ; same sign as operand -> ok
    mov byte [overflow_flag], 1
.no_ovf:
    pop ax
    pop di
    pop si
    ret

; ============================================================================
;  SUB32_CHECK  (subtracts BX:CX from DX:AX, sets overflow_flag on signed ovf)
; ============================================================================
SUB32_CHECK:
    push si
    push di
    mov si, dx                 ; sign of op1
    mov di, bx                 ; sign of op2
    sub ax, cx
    sbb dx, bx
    ; Signed overflow if sign(op1) != sign(op2) and sign(res) != sign(op1)
    push ax
    mov ax, si
    xor ax, di
    jns .no_ovf
    mov ax, si
    xor ax, dx
    jns .no_ovf
    mov byte [overflow_flag], 1
.no_ovf:
    pop ax
    pop di
    pop si
    ret

; ============================================================================
;  MUL32_S
;  Multiplies signed 32-bit [mul_a_hi:mul_a_lo] * [mul_b_hi:mul_b_lo]
;  Stores signed 32-bit result in [mul_r1:mul_r0].
;  Sets overflow_flag = 1 if result does not fit in signed 32-bit.
;  Pure 8086 implementation using 16x16 unsigned MUL partial products.
; ============================================================================
MUL32_S:
    push ax
    push bx
    push cx
    push dx

    ; Determine result sign
    mov ax, [mul_a_hi]
    xor ax, [mul_b_hi]
    and ah, 0x80
    mov [mul_neg], ah

    ; Absolute value of A
    test word [mul_a_hi], 0x8000
    jz .abs_b
    not word [mul_a_lo]
    not word [mul_a_hi]
    add word [mul_a_lo], 1
    adc word [mul_a_hi], 0

.abs_b:
    ; Absolute value of B
    test word [mul_b_hi], 0x8000
    jz .do_mul
    not word [mul_b_lo]
    not word [mul_b_hi]
    add word [mul_b_lo], 1
    adc word [mul_b_hi], 0

.do_mul:
    mov word [mul_r0], 0
    mov word [mul_r1], 0
    mov word [mul_r2], 0
    mov word [mul_r3], 0

    ; p0 = a_lo * b_lo -> r0:r1
    mov ax, [mul_a_lo]
    mul word [mul_b_lo]
    mov [mul_r0], ax
    mov [mul_r1], dx

    ; p1 = a_lo * b_hi -> r1:r2
    mov ax, [mul_a_lo]
    mul word [mul_b_hi]
    add [mul_r1], ax
    adc [mul_r2], dx
    adc word [mul_r3], 0

    ; p2 = a_hi * b_lo -> r1:r2
    mov ax, [mul_a_hi]
    mul word [mul_b_lo]
    add [mul_r1], ax
    adc [mul_r2], dx
    adc word [mul_r3], 0

    ; p3 = a_hi * b_hi -> r2:r3
    mov ax, [mul_a_hi]
    mul word [mul_b_hi]
    add [mul_r2], ax
    adc [mul_r3], dx

    ; Overflow if high 32 bits are non-zero
    mov ax, [mul_r2]
    or ax, [mul_r3]
    jz .check_signed_range
    mov byte [overflow_flag], 1
    jmp .apply_sign

.check_signed_range:
    cmp byte [mul_neg], 0
    jne .neg_range
    ; Positive max: 0x7FFFFFFF
    test word [mul_r1], 0x8000
    jz .apply_sign
    mov byte [overflow_flag], 1
    jmp .apply_sign
.neg_range:
    ; Negative min magnitude: 0x80000000
    cmp word [mul_r1], 0x8000
    jb .apply_sign
    ja .set_ovf
    cmp word [mul_r0], 0
    je .apply_sign
.set_ovf:
    mov byte [overflow_flag], 1

.apply_sign:
    cmp byte [mul_neg], 0
    je .done
    not word [mul_r0]
    not word [mul_r1]
    add word [mul_r0], 1
    adc word [mul_r1], 0

.done:
    pop dx
    pop cx
    pop bx
    pop ax
    ret
