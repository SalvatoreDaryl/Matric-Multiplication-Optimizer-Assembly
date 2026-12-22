; ============================================================================
;  NORMAL_MULTIPLICATION
;  Standard row-by-column formula:
;    C[i][j] = SUM(k = 0..cols_a-1) A[i][k] * B[k][j]
;  Uses three nested loops and row-major offset: (row * cols + col) * 2
;  Accumulates into signed 32-bit mat_c[].
; ============================================================================
NORMAL_MULTIPLICATION:
    mov word [tmp_i], 0
.loop_i:
    mov ax, [tmp_i]
    cmp ax, [rows_a]
    jge .done

    mov word [tmp_j], 0
.loop_j:
    mov ax, [tmp_j]
    cmp ax, [cols_b]
    jge .next_i

    ; Clear 32-bit sum accumulator
    mov word [tmp_sum_lo], 0
    mov word [tmp_sum_hi], 0

    mov word [tmp_k], 0
.loop_k:
    mov ax, [tmp_k]
    cmp ax, [cols_a]
    jge .store_c

    ; Offset of A[i][k] = (i * cols_a + k) * 2
    mov ax, [tmp_i]
    mul word [cols_a]
    add ax, [tmp_k]
    shl ax, 1
    mov si, mat_a
    add si, ax
    mov ax, [si]               ; AX = A[i][k]
    push ax                    ; save A[i][k]

    ; Offset of B[k][j] = (k * cols_b + j) * 2
    mov ax, [tmp_k]
    mul word [cols_b]
    add ax, [tmp_j]
    shl ax, 1
    mov si, mat_b
    add si, ax
    mov bx, [si]               ; BX = B[k][j]
    pop ax                     ; AX = A[i][k]

    ; Signed 16x16 -> 32-bit product in DX:AX
    imul bx
    call INC_MULT

    ; Add DX:AX into tmp_sum_hi:tmp_sum_lo (count addition when k > 0)
    mov cx, [tmp_sum_lo]
    mov bx, [tmp_sum_hi]
    call ADD32_CHECK
    mov [tmp_sum_lo], ax
    mov [tmp_sum_hi], dx

    cmp word [tmp_k], 0
    je .skip_add_cnt
    call INC_ADD
.skip_add_cnt:
    inc word [tmp_k]
    jmp .loop_k

.store_c:
    ; Offset of C[i][j] = (i * cols_b + j) * 4 (32-bit dword)
    mov ax, [tmp_i]
    mul word [cols_b]
    add ax, [tmp_j]
    shl ax, 1
    shl ax, 1
    mov di, mat_c
    add di, ax
    mov ax, [tmp_sum_lo]
    mov [di], ax
    mov ax, [tmp_sum_hi]
    mov [di+2], ax

    inc word [tmp_j]
    jmp .loop_j

.next_i:
    inc word [tmp_i]
    jmp .loop_i

.done:
    ret
