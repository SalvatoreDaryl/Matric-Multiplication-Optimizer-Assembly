; ============================================================================
;  STRASSEN_MULTIPLICATION
;  True recursive Strassen algorithm for square power-of-two matrices:
;    - Determines smallest P in {2, 4, 8} >= max(rows_a, cols_a, cols_b)
;    - Zero-pads A and B into P x P signed 32-bit matrices
;    - Calls STRASSEN_REC(pad_a, pad_b, pad_c, P)
;    - Extracts top-left rows_a x cols_b submatrix into mat_c[]
; ============================================================================
STRASSEN_MULTIPLICATION:
    ; Determine max(rows_a, cols_a, cols_b)
    mov ax, [rows_a]
    cmp ax, [cols_a]
    jge .chk_cb
    mov ax, [cols_a]
.chk_cb:
    cmp ax, [cols_b]
    jge .pick_pow2
    mov ax, [cols_b]

.pick_pow2:
    mov bx, 2
    cmp ax, 2
    jle .have_p
    mov bx, 4
    cmp ax, 4
    jle .have_p
    mov bx, 8
.have_p:
    mov [pad_size], bx

    ; Reset Strassen memory arena
    mov word [arena_top], strassen_arena

    ; Allocate pad_a, pad_b, pad_c (each P*P*4 bytes)
    mov ax, bx
    mul bx                     ; AX = P*P
    shl ax, 1
    shl ax, 1                  ; AX = P*P*4 bytes
    push ax                    ; save matrix byte size

    call ARENA_ALLOC
    mov [str_pad_a], ax
    call ZERO_BYTES

    pop ax
    push ax
    call ARENA_ALLOC
    mov [str_pad_b], ax
    call ZERO_BYTES

    pop ax
    push ax
    call ARENA_ALLOC
    mov [str_pad_c], ax
    call ZERO_BYTES
    pop ax

    ; Copy mat_a (16-bit signed) into str_pad_a (32-bit signed, stride P)
    mov word [tmp_i], 0
.copy_a_i:
    mov ax, [tmp_i]
    cmp ax, [rows_a]
    jge .copy_b_init
    mov word [tmp_j], 0
.copy_a_j:
    mov ax, [tmp_j]
    cmp ax, [cols_a]
    jge .copy_a_next_i
    ; src: mat_a[(i * cols_a + j) * 2]
    mov ax, [tmp_i]
    mul word [cols_a]
    add ax, [tmp_j]
    shl ax, 1
    mov si, mat_a
    add si, ax
    mov ax, [si]
    cwd                        ; sign-extend AX into DX:AX
    push ax
    push dx
    ; dst: pad_a[(i * P + j) * 4]
    mov ax, [tmp_i]
    mul word [pad_size]
    add ax, [tmp_j]
    shl ax, 1
    shl ax, 1
    mov di, [str_pad_a]
    add di, ax
    pop dx
    pop ax
    mov [di], ax
    mov [di+2], dx
    inc word [tmp_j]
    jmp .copy_a_j
.copy_a_next_i:
    inc word [tmp_i]
    jmp .copy_a_i

.copy_b_init:
    mov word [tmp_i], 0
.copy_b_i:
    mov ax, [tmp_i]
    cmp ax, [rows_b]
    jge .run_rec
    mov word [tmp_j], 0
.copy_b_j:
    mov ax, [tmp_j]
    cmp ax, [cols_b]
    jge .copy_b_next_i
    ; src: mat_b[(i * cols_b + j) * 2]
    mov ax, [tmp_i]
    mul word [cols_b]
    add ax, [tmp_j]
    shl ax, 1
    mov si, mat_b
    add si, ax
    mov ax, [si]
    cwd
    push ax
    push dx
    ; dst: pad_b[(i * P + j) * 4]
    mov ax, [tmp_i]
    mul word [pad_size]
    add ax, [tmp_j]
    shl ax, 1
    shl ax, 1
    mov di, [str_pad_b]
    add di, ax
    pop dx
    pop ax
    mov [di], ax
    mov [di+2], dx
    inc word [tmp_j]
    jmp .copy_b_j
.copy_b_next_i:
    inc word [tmp_i]
    jmp .copy_b_i

.run_rec:
    push word [pad_size]
    push word [str_pad_c]
    push word [str_pad_b]
    push word [str_pad_a]
    call STRASSEN_REC
    add sp, 8

    ; Extract top-left rows_a x cols_b from str_pad_c into mat_c
    mov word [tmp_i], 0
.ext_i:
    mov ax, [tmp_i]
    cmp ax, [rows_a]
    jge .done
    mov word [tmp_j], 0
.ext_j:
    mov ax, [tmp_j]
    cmp ax, [cols_b]
    jge .ext_next_i
    ; src: pad_c[(i * P + j) * 4]
    mov ax, [tmp_i]
    mul word [pad_size]
    add ax, [tmp_j]
    shl ax, 1
    shl ax, 1
    mov si, [str_pad_c]
    add si, ax
    mov bx, [si]
    mov dx, [si+2]
    push dx                    ; preserve high word across MUL
    ; dst: mat_c[(i * cols_b + j) * 4]
    mov ax, [tmp_i]
    mul word [cols_b]
    add ax, [tmp_j]
    shl ax, 1
    shl ax, 1
    mov di, mat_c
    add di, ax
    pop dx                     ; restore high word
    mov [di], bx
    mov [di+2], dx
    inc word [tmp_j]
    jmp .ext_j
.ext_next_i:
    inc word [tmp_i]
    jmp .ext_i

.done:
    ret

; ============================================================================
;  ARENA_ALLOC  (AX = byte count -> returns pointer in AX)
; ============================================================================
ARENA_ALLOC:
    push bx
    mov bx, [arena_top]
    add [arena_top], ax
    mov ax, bx
    pop bx
    ret

; ZERO_BYTES (AX = start pointer, [bp+4] = byte count pushed before call)
ZERO_BYTES:
    push bp
    mov bp, sp
    push ax
    push cx
    push di
    mov di, ax
    mov cx, [bp+4]             ; peek size pushed before call (safe inside init)
    shr cx, 1
    xor ax, ax
    rep stosw
    pop di
    pop cx
    pop ax
    pop bp
    ret

; ============================================================================
;  MAT32_ADD (SI=src1, DI=src2, BX=dst, CX=elem_count)
;  Computes dst[k] = src1[k] + src2[k], incrementing add_count per element.
; ============================================================================
MAT32_ADD:
    push ax
    push bx
    push cx
    push dx
    push si
    push di
.loop:
    mov ax, [si]
    mov dx, [si+2]
    push cx
    mov cx, [di]
    push bx
    mov bx, [di+2]
    call ADD32_CHECK
    pop bx
    pop cx
    mov [bx], ax
    mov [bx+2], dx
    call INC_ADD
    add si, 4
    add di, 4
    add bx, 4
    loop .loop
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret

; ============================================================================
;  MAT32_SUB (SI=src1, DI=src2, BX=dst, CX=elem_count)
;  Computes dst[k] = src1[k] - src2[k], incrementing sub_count per element.
; ============================================================================
MAT32_SUB:
    push ax
    push bx
    push cx
    push dx
    push si
    push di
.loop:
    mov ax, [si]
    mov dx, [si+2]
    push cx
    mov cx, [di]
    push bx
    mov bx, [di+2]
    call SUB32_CHECK
    pop bx
    pop cx
    mov [bx], ax
    mov [bx+2], dx
    call INC_SUB
    add si, 4
    add di, 4
    add bx, 4
    loop .loop
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret

; ============================================================================
;  SPLIT_QUAD (src=AX, dst=DI, row_off=BX, col_off=CX, n=DX)
;  Copies an h x h (h = n/2) quadrant from n x n matrix src into contiguous dst.
; ============================================================================
SPLIT_QUAD:
    push bp
    mov bp, sp
    push ax
    push bx
    push cx
    push dx
    push si
    push di

    ; Save params on stack
    push ax                    ; [bp-14] = src
    push di                    ; [bp-16] = dst
    push bx                    ; [bp-18] = row_off
    push cx                    ; [bp-20] = col_off
    push dx                    ; [bp-22] = n
    mov ax, dx
    shr ax, 1
    push ax                    ; [bp-24] = h = n / 2

    xor bx, bx                 ; r = 0
.row_loop:
    cmp bx, [bp-24]
    jge .done
    xor cx, cx                 ; c = 0
.col_loop:
    cmp cx, [bp-24]
    jge .next_row
    ; src offset = ((row_off + r) * n + (col_off + c)) * 4
    mov ax, [bp-18]
    add ax, bx
    mul word [bp-22]
    add ax, [bp-20]
    add ax, cx
    shl ax, 1
    shl ax, 1
    mov si, [bp-14]
    add si, ax
    ; Copy dword to dst
    mov di, [bp-16]
    mov ax, [si]
    mov [di], ax
    mov ax, [si+2]
    mov [di+2], ax
    add word [bp-16], 4
    inc cx
    jmp .col_loop
.next_row:
    inc bx
    jmp .row_loop

.done:
    add sp, 12
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    pop bp
    ret

; ============================================================================
;  JOIN_QUAD (src=SI, dst=AX, row_off=BX, col_off=CX, n=DX)
;  Copies an h x h (h = n/2) contiguous matrix src into quadrant of n x n dst.
; ============================================================================
JOIN_QUAD:
    push bp
    mov bp, sp
    push ax
    push bx
    push cx
    push dx
    push si
    push di

    push si                    ; [bp-14] = src
    push ax                    ; [bp-16] = dst
    push bx                    ; [bp-18] = row_off
    push cx                    ; [bp-20] = col_off
    push dx                    ; [bp-22] = n
    mov ax, dx
    shr ax, 1
    push ax                    ; [bp-24] = h

    xor bx, bx                 ; r = 0
.row_loop:
    cmp bx, [bp-24]
    jge .done
    xor cx, cx                 ; c = 0
.col_loop:
    cmp cx, [bp-24]
    jge .next_row
    ; dst offset = ((row_off + r) * n + (col_off + c)) * 4
    mov ax, [bp-18]
    add ax, bx
    mul word [bp-22]
    add ax, [bp-20]
    add ax, cx
    shl ax, 1
    shl ax, 1
    mov di, [bp-16]
    add di, ax
    ; Copy dword from src
    mov si, [bp-14]
    mov ax, [si]
    mov [di], ax
    mov ax, [si+2]
    mov [di+2], ax
    add word [bp-14], 4
    inc cx
    jmp .col_loop
.next_row:
    inc bx
    jmp .row_loop

.done:
    add sp, 12
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    pop bp
    ret

; ============================================================================
;  STRASSEN_REC(A_ptr, B_ptr, C_ptr, n)  [cdecl stack args]
;    [bp+4]  = A_ptr
;    [bp+6]  = B_ptr
;    [bp+8]  = C_ptr
;    [bp+10] = n (1, 2, 4, or 8)
;
;  Implements the exact 7 Strassen products:
;    M1 = (A11 + A22)(B11 + B22)
;    M2 = (A21 + A22)B11
;    M3 = A11(B12 - B22)
;    M4 = A22(B21 - B11)
;    M5 = (A11 + A12)B22
;    M6 = (A21 - A11)(B11 + B12)
;    M7 = (A12 - A22)(B21 + B22)
;  And combinations:
;    C11 = M1 + M4 - M5 + M7
;    C12 = M3 + M5
;    C21 = M2 + M4
;    C22 = M1 - M2 + M3 + M6
; ============================================================================
STRASSEN_REC:
    push bp
    mov bp, sp
    sub sp, 44                 ; local pointers for quadrants & M1..M7

    ; Base case: n == 1 -> single signed 32x32 multiply
    mov ax, [bp+10]
    cmp ax, 1
    jne .recurse

    mov si, [bp+4]
    mov ax, [si]
    mov [mul_a_lo], ax
    mov ax, [si+2]
    mov [mul_a_hi], ax

    mov si, [bp+6]
    mov ax, [si]
    mov [mul_b_lo], ax
    mov ax, [si+2]
    mov [mul_b_hi], ax

    call MUL32_S
    call INC_MULT

    mov di, [bp+8]
    mov ax, [mul_r0]
    mov [di], ax
    mov ax, [mul_r1]
    mov [di+2], ax

    mov sp, bp
    pop bp
    ret

.recurse:
    ; Save arena_top so all temp matrices are freed on return
    mov ax, [arena_top]
    mov [bp-2], ax             ; saved arena_top

    ; h = n / 2
    mov ax, [bp+10]
    shr ax, 1
    mov [bp-4], ax             ; h

    ; elems = h * h
    mul ax
    mov [bp-6], ax             ; elems = h*h

    ; bytes = elems * 4
    shl ax, 1
    shl ax, 1
    mov [bp-8], ax             ; bytes per submatrix

    ; Allocate 8 quadrants + 2 temp buffers + 7 M buffers
    mov ax, [bp-8]
    call ARENA_ALLOC
    mov [bp-10], ax            ; A11
    mov ax, [bp-8]
    call ARENA_ALLOC
    mov [bp-12], ax            ; A12
    mov ax, [bp-8]
    call ARENA_ALLOC
    mov [bp-14], ax            ; A21
    mov ax, [bp-8]
    call ARENA_ALLOC
    mov [bp-16], ax            ; A22

    mov ax, [bp-8]
    call ARENA_ALLOC
    mov [bp-18], ax            ; B11
    mov ax, [bp-8]
    call ARENA_ALLOC
    mov [bp-20], ax            ; B12
    mov ax, [bp-8]
    call ARENA_ALLOC
    mov [bp-22], ax            ; B21
    mov ax, [bp-8]
    call ARENA_ALLOC
    mov [bp-24], ax            ; B22

    mov ax, [bp-8]
    call ARENA_ALLOC
    mov [bp-26], ax            ; T1
    mov ax, [bp-8]
    call ARENA_ALLOC
    mov [bp-28], ax            ; T2

    mov ax, [bp-8]
    call ARENA_ALLOC
    mov [bp-30], ax            ; M1
    mov ax, [bp-8]
    call ARENA_ALLOC
    mov [bp-32], ax            ; M2
    mov ax, [bp-8]
    call ARENA_ALLOC
    mov [bp-34], ax            ; M3
    mov ax, [bp-8]
    call ARENA_ALLOC
    mov [bp-36], ax            ; M4
    mov ax, [bp-8]
    call ARENA_ALLOC
    mov [bp-38], ax            ; M5
    mov ax, [bp-8]
    call ARENA_ALLOC
    mov [bp-40], ax            ; M6
    mov ax, [bp-8]
    call ARENA_ALLOC
    mov [bp-42], ax            ; M7

    ; --- Split A into A11, A12, A21, A22 ---
    mov dx, [bp+10]
    mov ax, [bp+4]
    mov di, [bp-10]            ; A11
    xor bx, bx
    xor cx, cx
    call SPLIT_QUAD

    mov di, [bp-12]            ; A12
    xor bx, bx
    mov cx, [bp-4]
    call SPLIT_QUAD

    mov di, [bp-14]            ; A21
    mov bx, [bp-4]
    xor cx, cx
    call SPLIT_QUAD

    mov di, [bp-16]            ; A22
    mov bx, [bp-4]
    mov cx, [bp-4]
    call SPLIT_QUAD

    ; --- Split B into B11, B12, B21, B22 ---
    mov ax, [bp+6]
    mov di, [bp-18]            ; B11
    xor bx, bx
    xor cx, cx
    call SPLIT_QUAD

    mov di, [bp-20]            ; B12
    xor bx, bx
    mov cx, [bp-4]
    call SPLIT_QUAD

    mov di, [bp-22]            ; B21
    mov bx, [bp-4]
    xor cx, cx
    call SPLIT_QUAD

    mov di, [bp-24]            ; B22
    mov bx, [bp-4]
    mov cx, [bp-4]
    call SPLIT_QUAD

    ; --- M1 = (A11 + A22)(B11 + B22) ---
    mov cx, [bp-6]
    mov si, [bp-10]
    mov di, [bp-16]
    mov bx, [bp-26]
    call MAT32_ADD             ; T1 = A11 + A22
    mov si, [bp-18]
    mov di, [bp-24]
    mov bx, [bp-28]
    call MAT32_ADD             ; T2 = B11 + B22
    push word [bp-4]
    push word [bp-30]
    push word [bp-28]
    push word [bp-26]
    call STRASSEN_REC
    add sp, 8

    ; --- M2 = (A21 + A22) * B11 ---
    mov cx, [bp-6]
    mov si, [bp-14]
    mov di, [bp-16]
    mov bx, [bp-26]
    call MAT32_ADD             ; T1 = A21 + A22
    push word [bp-4]
    push word [bp-32]
    push word [bp-18]
    push word [bp-26]
    call STRASSEN_REC
    add sp, 8

    ; --- M3 = A11 * (B12 - B22) ---
    mov cx, [bp-6]
    mov si, [bp-20]
    mov di, [bp-24]
    mov bx, [bp-28]
    call MAT32_SUB             ; T2 = B12 - B22
    push word [bp-4]
    push word [bp-34]
    push word [bp-28]
    push word [bp-10]
    call STRASSEN_REC
    add sp, 8

    ; --- M4 = A22 * (B21 - B11) ---
    mov cx, [bp-6]
    mov si, [bp-22]
    mov di, [bp-18]
    mov bx, [bp-28]
    call MAT32_SUB             ; T2 = B21 - B11
    push word [bp-4]
    push word [bp-36]
    push word [bp-28]
    push word [bp-16]
    call STRASSEN_REC
    add sp, 8

    ; --- M5 = (A11 + A12) * B22 ---
    mov cx, [bp-6]
    mov si, [bp-10]
    mov di, [bp-12]
    mov bx, [bp-26]
    call MAT32_ADD             ; T1 = A11 + A12
    push word [bp-4]
    push word [bp-38]
    push word [bp-24]
    push word [bp-26]
    call STRASSEN_REC
    add sp, 8

    ; --- M6 = (A21 - A11)(B11 + B12) ---
    mov cx, [bp-6]
    mov si, [bp-14]
    mov di, [bp-10]
    mov bx, [bp-26]
    call MAT32_SUB             ; T1 = A21 - A11
    mov si, [bp-18]
    mov di, [bp-20]
    mov bx, [bp-28]
    call MAT32_ADD             ; T2 = B11 + B12
    push word [bp-4]
    push word [bp-40]
    push word [bp-28]
    push word [bp-26]
    call STRASSEN_REC
    add sp, 8

    ; --- M7 = (A12 - A22)(B21 + B22) ---
    mov cx, [bp-6]
    mov si, [bp-12]
    mov di, [bp-16]
    mov bx, [bp-26]
    call MAT32_SUB             ; T1 = A12 - A22
    mov si, [bp-22]
    mov di, [bp-24]
    mov bx, [bp-28]
    call MAT32_ADD             ; T2 = B21 + B22
    push word [bp-4]
    push word [bp-42]
    push word [bp-28]
    push word [bp-26]
    call STRASSEN_REC
    add sp, 8

    ; --- Combine C11 = M1 + M4 - M5 + M7 ---
    mov cx, [bp-6]
    mov si, [bp-30]            ; M1
    mov di, [bp-36]            ; M4
    mov bx, [bp-26]            ; T1 = M1 + M4
    call MAT32_ADD
    mov si, [bp-26]
    mov di, [bp-38]            ; M5
    mov bx, [bp-28]            ; T2 = T1 - M5
    call MAT32_SUB
    mov si, [bp-28]
    mov di, [bp-42]            ; M7
    mov bx, [bp-26]            ; T1 = T2 + M7
    call MAT32_ADD
    mov si, [bp-26]
    mov ax, [bp+8]             ; C
    xor bx, bx
    xor cx, cx
    mov dx, [bp+10]
    call JOIN_QUAD

    ; --- Combine C12 = M3 + M5 ---
    mov cx, [bp-6]
    mov si, [bp-34]            ; M3
    mov di, [bp-38]            ; M5
    mov bx, [bp-26]
    call MAT32_ADD
    mov si, [bp-26]
    mov ax, [bp+8]
    xor bx, bx
    mov cx, [bp-4]
    mov dx, [bp+10]
    call JOIN_QUAD

    ; --- Combine C21 = M2 + M4 ---
    mov cx, [bp-6]
    mov si, [bp-32]            ; M2
    mov di, [bp-36]            ; M4
    mov bx, [bp-26]
    call MAT32_ADD
    mov si, [bp-26]
    mov ax, [bp+8]
    mov bx, [bp-4]
    xor cx, cx
    mov dx, [bp+10]
    call JOIN_QUAD

    ; --- Combine C22 = M1 - M2 + M3 + M6 ---
    mov cx, [bp-6]
    mov si, [bp-30]            ; M1
    mov di, [bp-32]            ; M2
    mov bx, [bp-26]            ; T1 = M1 - M2
    call MAT32_SUB
    mov si, [bp-26]
    mov di, [bp-34]            ; M3
    mov bx, [bp-28]            ; T2 = T1 + M3
    call MAT32_ADD
    mov si, [bp-28]
    mov di, [bp-40]            ; M6
    mov bx, [bp-26]            ; T1 = T2 + M6
    call MAT32_ADD
    mov si, [bp-26]
    mov ax, [bp+8]
    mov bx, [bp-4]
    mov cx, [bp-4]
    mov dx, [bp+10]
    call JOIN_QUAD

    ; Free arena allocations for this recursion level
    mov ax, [bp-2]
    mov [arena_top], ax

    mov sp, bp
    pop bp
    ret
