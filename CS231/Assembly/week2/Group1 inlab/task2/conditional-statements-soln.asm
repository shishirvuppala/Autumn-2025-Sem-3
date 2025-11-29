; db -> define byte
; dw -> define word (16 bits)
; dd -> define double word (32 bits)
; dq -> define quad word (64 bits)
section .data
    fizz_msg db "fizz"
    buzz_msg db "buzz"
    fizz_len equ 4
    buzz_len equ 4

section .bss
    input_buf resb 20  ; Reserve 20 bytes for input
    num     resq 1     ; 64-bit integer

section .text
    global _start ; essentially just means start here


_start:
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;; START OF YOUR CODE ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
    ; Take in 2 numbers (x, y) as input from user
    ; You can do this using read(0, input_buffer, size) syscall
    ; Now convert input string to number (in RAX)
    mov rax, 0      ; syscall number for read
    mov rdi, 0      ; stdin
    mov rsi, input_buf
    mov rdx, 20
    syscall

    ; The below code simply converts input string to a number, don't worry about it
    mov rsi, input_buf  ; rsi points to buffer
    xor rax, rax        ; accumulator = 0

.convert1:
    movzx rcx, byte [rsi] ; load byte
    cmp rcx, 10           ; check for newline
    je .done1
    sub rcx, '0'          ; convert ASCII to digit
    imul rax, rax, 10
    add rax, rcx
    inc rsi
    jmp .convert1

.done1:
    ; Now RAX contains the number entered
    mov r14, rax
    mov r12, 0
    mov r13, 0

    mov rcx, 3
    xor rdx, rdx  ; clear rdx for division
    div rcx       ; RAX = RAX / 3, RDX = RAX % 3
    cmp rdx, 0
    jnz .not_fizz
    mov r12, 1 ; Set flag for fizz

.not_fizz:
    mov rax, r14

    mov rcx, 5
    xor rdx, rdx  ; clear rdx for division
    div rcx       ; RAX = RAX / 5, RDX = RAX % 5
    cmp rdx, 0
    jnz .not_buzz
    mov r13, 1 ; Set flag for buzz

.not_buzz:
    ; Now check flags and print appropriate message
    cmp r12, 1
    jnz .no_fizz
    ; Print "fizz"
    mov rax, 1               ; syscall: write
    mov rdi, 1               ; fd: stdout
    mov rsi, fizz_msg        ; rsi = pointer to fizz message
    mov rdx, fizz_len        ; rdx = length of fizz message
    syscall

.no_fizz:
    cmp r13, 1
    jnz .no_buzz
    ; Print "buzz"
    mov rax, 1               ; syscall: write
    mov rdi, 1               ; fd: stdout
    mov rsi, buzz_msg        ; rsi = pointer to buzz message
    mov rdx, buzz_len        ; rdx = length of buzz message
    syscall 
.no_buzz:
    ; If neither fizz nor buzz, do nothing
    ; Exit program
    mov rax, 60              ; syscall: exit
    xor rdi, rdi             ; exit code 0
    syscall
