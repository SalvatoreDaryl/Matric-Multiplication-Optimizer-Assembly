;  BUILT-IN DEMO DATA
; ============================================================================
demo2_a dw 1, 2, 3, 4
demo2_b dw 5, 6, 7, 8

demo4_a dw 1, 2, -1, 3,  0, 4, 2, -2,  5, -1, 3, 1,  -2, 3, 0, 4
demo4_b dw 2, -1, 4, 0,  3, 1, -2, 5,  -1, 2, 1, 3,  4, 0, 2, -1

demo5_a dw 1, 2, 3, 4, 5,  6, -1, 2, 0, 3,  -2, 4, 1, 5, -3,  3, 0, -4, 2, 1,  5, -2, 1, 3, 4
demo5_b dw 2, 1, 0, -1, 3,  -1, 3, 2, 4, 1,  4, -2, 1, 0, 2,  1, 5, -3, 2, -1,  3, 0, 2, 1, 4

; ============================================================================
;  STATE & ARITHMETIC VARIABLES
; ============================================================================
rows_a          dw 2
cols_a          dw 2
rows_b          dw 2
cols_b          dw 2
pad_size        dw 0

mult_lo         dw 0
mult_hi         dw 0
add_lo          dw 0
add_hi          dw 0
sub_lo          dw 0
sub_hi          dw 0
overflow_flag   db 0

mul_a_lo        dw 0
mul_a_hi        dw 0
mul_b_lo        dw 0
mul_b_hi        dw 0
mul_r0          dw 0
mul_r1          dw 0
mul_r2          dw 0
mul_r3          dw 0
mul_neg         db 0

tmp_i           dw 0
tmp_j           dw 0
tmp_k           dw 0
tmp_sum_lo      dw 0
tmp_sum_hi      dw 0
mp_a_lo         dw 0
mp_a_hi         dw 0
mp_b_lo         dw 0
mp_b_hi         dw 0
mp_p_lo         dw 0
mp_p_hi         dw 0
mp_coeff        db 0
mp_has_term     db 0
arena_top       dw 0
str_pad_a       dw 0
str_pad_b       dw 0
str_pad_c       dw 0
