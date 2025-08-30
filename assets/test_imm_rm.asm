bits 16

test_label0:
jnz test_label1
jnz test_label0
test_label1:
jnz test_label0
jnz test_label1

; jnz test_label1

; test_label3:

; jnz test_label1

; add ah, bl

; test_label0:
; jnz test_label0

; add cx, bx
; jnz test_label0

; test_label1:
; jnz test_label0
; jnz test_label1
; jnz test_label3


; jnz test_label1