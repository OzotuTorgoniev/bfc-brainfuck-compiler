#include <stdio.h>
#include "codegen.h"

void emit_header(FILE *out) {
    fputs(
        "global _start\n"
        "section .bss\n"
        "tape resb 30000\n"
        "section .text\n"
        "_start:\n"
        "mov r13, tape\n",
        out
    );
}

void emit_add(FILE *out, int n) {
    fprintf(out, "add byte [r13], %d\n", n);
}

void emit_sub(FILE *out, int n) {
    fprintf(out, "sub byte [r13], %d\n", n);
}

void emit_right(FILE *out, int n) {
    fprintf(out, "add r13, %d\n", n);
}

void emit_left(FILE *out, int n) {
    fprintf(out, "sub r13, %d\n", n);
}

void emit_output(FILE *out) {
    fputs(
        "mov rax, 1\n"
        "mov rdi, 1\n"
        "mov rsi, r13\n"
        "mov rdx, 1\n"
        "syscall\n",
        out
    );
}

void emit_input(FILE *out) {
    fputs(
        "mov rax, 0\n"
        "mov rdi, 0\n"
        "mov rsi, r13\n"
        "mov rdx, 1\n"
        "syscall\n",
        out
    );
}

void emit_loop_start(FILE *out, int id) {
    fprintf(out,
        "L%d:\ncmp byte [r13], 0\nje L%de\n",
        id, id
    );
}

void emit_loop_end(FILE *out, int id) {
    fprintf(out,
        "jmp L%d\nL%de:\n",
        id, id
    );
}

void emit_exit(FILE *out) {
    fputs(
        "mov rax, 60\n"
        "xor rdi, rdi\n"
        "syscall\n",
        out
    );
}
