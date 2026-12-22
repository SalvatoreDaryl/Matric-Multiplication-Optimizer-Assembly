; Stage all dimensions and cells before committing, so Esc is lossless.
draft_rows dw 0
draft_inner dw 0
draft_cols dw 0
input_index dw 0
input_base dw 0
input_rows dw 0
input_cols dw 0
entry_text times 7 db 0
entry_length dw 0
bad_value db 0

CUSTOM_INPUT:
    call FRAME
    LABEL 3,5,WHITE,'NEW MATRICES'
    LABEL 5,5,AQUA,'Choose the dimensions of A and B.'
    LABEL 8,5,WHITE,'Rows of A'
    LABEL 11,5,WHITE,'Columns of A = rows of B'
    LABEL 14,5,WHITE,'Columns of B'
    LABEL 18,5,BASE,'Matching the inner dimensions makes A x B possible.'
    LABEL 24,4,SELECTED,'1-8  Set dimension and advance                   Esc  Cancel'
    mov di, OFFSET_AT(8,38)
    mov si, draft_rows
    mov cx, 3
.dimension:
    mov word [di], 303Fh
    push di
    push si
    push cx
    call PRESENT
.key:
    call READ_KEY
    cmp al, 27
    je .cancel
    sub al, '1'
    cmp al, 7
    ja .key
    pop cx
    pop si
    pop di
    inc ax
    mov [si], ax
    add al, '0'
    mov ah, GOLD
    mov [di], ax
    add di, 480
    add si, 2
    loop .dimension

    xor ax, ax
    mov di, draft_a
    mov cx, 128
    rep stosw
    mov ax, [draft_rows]
    mov bx, [draft_inner]
    mov si, draft_a
    call ENTER_GRID
    jc .return
    mov ax, [draft_inner]
    mov bx, [draft_cols]
    mov si, draft_b
    call ENTER_GRID
    jc .return
    mov ax, [draft_rows]
    mov [rows_a], ax
    mov ax, [draft_inner]
    mov [cols_a], ax
    mov [rows_b], ax
    mov ax, [draft_cols]
    mov [cols_b], ax
    mov si, draft_a
    mov di, mat_a
    mov cx, 128
    rep movsw
    mov byte [preview_b], 0
    mov byte [selection], 3
.return:
    ret
.cancel:
    pop cx
    pop si
    pop di
    ret

; AX rows, BX columns, SI draft buffer. Return carry on cancellation.
ENTER_GRID:
    mov [input_rows], ax
    mov [input_cols], bx
    mov [input_base], si
    mov word [input_index], 0
.next:
    mov word [entry_length], 0
    mov byte [bad_value], 0
.draw:
    call FRAME
    LABEL 2,4,WHITE,'ENTER MATRIX A'
    cmp word [input_base], draft_a
    je .show
    mov byte [OFFSET_AT(2,17)], 'B'
.show:
    LABEL 2,46,AQUA,'Signed values  -10000 to 10000'
    mov ax, [input_rows]
    mov cx, [input_cols]
    mov si, [input_base]
    call INPUT_GRID
    mov ax, [input_index]
    xor dx, dx
    div word [input_cols]
    mov bx, dx
    mov cx, 160
    mul cx
    mov di, OFFSET_AT(5,6)
    add di, ax
    mov cl, 4
    shl bx, cl
    add di, bx
    push di
    mov ax, 3020h
    mov cx, 7
    rep stosw
    pop di
    mov si, entry_text
    mov bx, [entry_length]
    mov byte [si+bx], 0
    mov ah, BAR
    call PUTS
    mov word [di], 305Fh
    LABEL 16,5,GOLD,'Type a number, then press Enter to advance.'
    LABEL 18,5,BASE,'Empty entries become zero. Backspace also revisits the previous cell.'
    cmp byte [bad_value], 0
    je .footer
    LABEL 20,5,ALERT,'Invalid value. Use digits and an optional leading minus sign.'
.footer:
    LABEL 24,4,SELECTED,'Enter  Save cell       Backspace  Edit       Esc  Discard changes'
    call PRESENT
.read:
    call READ_KEY
    cmp al, 27
    je .cancel
    cmp al, 8
    je .erase
    cmp al, 13
    je .save
    mov bx, [entry_length]
    cmp bx, 6
    jae .bad
    cmp al, '-'
    jne .digit
    test bx, bx
    jnz .bad
    jmp .append
.digit:
    cmp al, '0'
    jb .bad
    cmp al, '9'
    ja .bad
.append:
    mov [entry_text+bx], al
    inc word [entry_length]
    mov byte [bad_value], 0
    jmp .draw
.erase:
    mov byte [bad_value], 0
    cmp word [entry_length], 0
    je .back
    dec word [entry_length]
    jmp .draw
.back:
    cmp word [input_index], 0
    je .read
    dec word [input_index]
    jmp .next
.cancel:
    stc
    ret
.bad:
    mov byte [bad_value], 1
    jmp .draw
.save:
    cmp byte [bad_value], 0
    jne .read
    xor ax, ax
    mov si, entry_text
    cmp byte [si], '-'
    jne .parse
    inc si
    cmp byte [si], 0
    je .bad
.parse:
    cmp byte [si], 0
    je .sign
    ; Reject before multiplication can wrap a 16-bit magnitude.
    cmp ax, 1000
    ja .bad
    mov cx, 10
    mul cx
    mov bl, [si]
    sub bl, '0'
    xor bh, bh
    add ax, bx
    cmp ax, 10000
    ja .bad
    inc si
    jmp .parse
.sign:
    cmp byte [entry_text], '-'
    jne .store
    neg ax
.store:
    mov di, [input_index]
    shl di, 1
    add di, [input_base]
    mov [di], ax
    inc word [input_index]
    mov ax, [input_rows]
    mul word [input_cols]
    cmp ax, [input_index]
    jne .next
    clc
    ret
