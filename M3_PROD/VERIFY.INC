; Keep a reference result and independent status for each method.
; Each record contains products, additions, subtractions, padding and status.
RECORD_SIZE equ 10
OK equ 0
OVERFLOW equ 1
MISMATCH equ 2
SKIPPED equ 3
stats times 3*RECORD_SIZE db 0
methods dw NORMAL_MULTIPLICATION, STRASSEN_MULTIPLICATION, MOOSBAUER_MULTIPLICATION
method_index dw 0
selection db 0

; ZF is set only for a pair of 5x5 matrices. rows_b always equals cols_a.
IS_FIVE:
    cmp word [rows_a], 5
    jne .done
    cmp word [cols_a], 5
    jne .done
    cmp word [cols_b], 5
.done:
    ret

; Selection 0..2 runs one method, 3 runs the comparison.
; Even in single mode the baseline is computed for verification.
CALCULATE:
    mov word [method_index], 0
.next:
    mov ax, [method_index]
    mov bx, RECORD_SIZE
    mul bx
    mov di, stats
    add di, ax
    mov word [di+8], SKIPPED
    mov ax, [method_index]
    test ax, ax
    jz .run
    cmp byte [selection], 3
    je .supported
    cmp [selection], al
    jne .advance
.supported:
    cmp ax, 2
    jne .run
    call IS_FIVE
    jne .advance
.run:
    push di
    call RESET_COUNTERS
    call CLEAR_RESULT_C
    mov word [pad_size], 0
    mov bx, [method_index]
    shl bx, 1
    call word [methods+bx]
    pop di
    mov ax, [mult_lo]
    mov [di], ax
    mov ax, [add_lo]
    mov [di+2], ax
    mov ax, [sub_lo]
    mov [di+4], ax
    mov ax, [pad_size]
    mov [di+6], ax
    mov word [di+8], OK
    cmp byte [overflow_flag], 0
    je .check
    mov word [di+8], OVERFLOW
    jmp .advance
.check:
    ; Both buffers include the zeroed inactive tail.
    push di
    mov si, mat_c
    mov di, ref_c
    mov cx, 2*MAX_ELEMS
    cmp word [method_index], 0
    jne .compare
    rep movsw
    pop di
    jmp .advance
.compare:
    repe cmpsw
    pop di
    je .advance
    mov word [di+8], MISMATCH
.advance:
    inc word [method_index]
    cmp word [method_index], 3
    jb .next
    ret
