; ============================================================================
;  MOOSBAUER_MULTIPLICATION
;  Exact bilinear 5x5 scheme using 93 scalar multiplications.
;  Source: jakobmoosbauer/symmetric-flips (555m93_lifted.txt)
;  Ref:    Moosbauer & Poole (2025), arXiv:2502.04514
;          Kauers & Wood (2025),     arXiv:2505.05896
;
;  Coefficients in {-2, -1, +1, +2} are applied using pure addition /
;  subtraction loops (NO hidden scalar multiplications!).
;  Each rank-1 term performs EXACTLY 1 multiplication: P = sumA * sumB.
; ============================================================================
MOOSBAUER_MULTIPLICATION:
    ; Clear per-element first-write tracking for C (25 entries)
    push ax
    push cx
    push di
    mov di, mp_c_seen
    mov cx, 25
    xor al, al
    rep stosb
    pop di
    pop cx
    pop ax

    mov si, mp_scheme_data     ; SI walks sparse coefficient stream
    mov cx, MP_NUM_TERMS       ; 93 rank-1 products

.term_loop:
    push cx

    ; --- 1. Compute sumA = SUM(U[r,k] * A[idx]) ---
    mov word [mp_a_lo], 0
    mov word [mp_a_hi], 0
    mov byte [mp_has_term], 0
    lodsb                      ; AL = count_U
    xor ch, ch
    mov cl, al
.u_loop:
    push cx
    lodsb                      ; AL = signed coeff (-2,-1,+1,+2)
    mov [mp_coeff], al
    lodsb                      ; AL = index (0..24)
    xor ah, ah
    shl ax, 1                  ; word offset in mat_a
    mov di, mat_a
    add di, ax
    mov ax, [di]
    cwd                        ; sign-extend A[idx] to DX:AX
    call MP_ACCUM_A
    pop cx
    loop .u_loop

    ; --- 2. Compute sumB = SUM(V[r,k] * B[idx]) ---
    mov word [mp_b_lo], 0
    mov word [mp_b_hi], 0
    mov byte [mp_has_term], 0
    lodsb                      ; AL = count_V
    xor ch, ch
    mov cl, al
.v_loop:
    push cx
    lodsb                      ; AL = signed coeff
    mov [mp_coeff], al
    lodsb                      ; AL = index (0..24)
    xor ah, ah
    shl ax, 1                  ; word offset in mat_b
    mov di, mat_b
    add di, ax
    mov ax, [di]
    cwd
    call MP_ACCUM_B
    pop cx
    loop .v_loop

    ; --- 3. Compute P = sumA * sumB  (EXACTLY 1 multiplication per term) ---
    mov ax, [mp_a_lo]
    mov [mul_a_lo], ax
    mov ax, [mp_a_hi]
    mov [mul_a_hi], ax
    mov ax, [mp_b_lo]
    mov [mul_b_lo], ax
    mov ax, [mp_b_hi]
    mov [mul_b_hi], ax
    call MUL32_S
    call INC_MULT
    mov ax, [mul_r0]
    mov [mp_p_lo], ax
    mov ax, [mul_r1]
    mov [mp_p_hi], ax

    ; --- 4. Accumulate C[idx] += W[r,k] * P ---
    lodsb                      ; AL = count_W
    xor ch, ch
    mov cl, al
.w_loop:
    push cx
    lodsb                      ; AL = signed coeff
    mov [mp_coeff], al
    lodsb                      ; AL = output index (0..24)
    xor ah, ah
    mov bx, ax                 ; BX = element index (0..24) for mp_c_seen
    shl ax, 1
    shl ax, 1                  ; dword offset in mat_c
    mov di, mat_c
    add di, ax
    call MP_ACCUM_C
    pop cx
    loop .w_loop

    pop cx
    dec cx
    jnz .term_loop
    ret

