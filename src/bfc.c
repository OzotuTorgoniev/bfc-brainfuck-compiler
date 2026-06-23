#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bfc.h"

static int stack[10000];
static int sp = 0;
static int label_id = 0;

static void write_str(FILE *f, const char *s) {
    fwrite(s, 1, strlen(s), f);
}

void compile(const char *input_file, const char *output_bin) {
    FILE *in = fopen(input_file, "r");
    FILE *out = fopen("out.asm", "w");

    write_str(out,
        "global _start\n"
        "section .bss\n"
        "tape resb 30000\n"
        "section .text\n"
        "_start:\n"
        "mov r13, tape\n"
    );

    int c;

    while ((c = fgetc(in)) != EOF) {

        if (c == '+') {
            int n = 1;
            while ((c = fgetc(in)) == '+') n++;
            ungetc(c, in);

            char b[64];
            sprintf(b, "add byte [r13], %d\n", n);
            write_str(out, b);
        }

        else if (c == '-') {
            int n = 1;
            while ((c = fgetc(in)) == '-') n++;
            ungetc(c, in);

            char b[64];
            sprintf(b, "sub byte [r13], %d\n", n);
            write_str(out, b);
        }

        else if (c == '>') {
            int n = 1;
            while ((c = fgetc(in)) == '>') n++;
            ungetc(c, in);

            char b[64];
            sprintf(b, "add r13, %d\n", n);
            write_str(out, b);
        }

        else if (c == '<') {
            int n = 1;
            while ((c = fgetc(in)) == '<') n++;
            ungetc(c, in);

            char b[64];
            sprintf(b, "sub r13, %d\n", n);
            write_str(out, b);
        }

        else if (c == '.') {
            write_str(out,
                "mov rax, 1\n"
                "mov rdi, 1\n"
                "mov rsi, r13\n"
                "mov rdx, 1\n"
                "syscall\n"
            );
        }

        else if (c == ',') {
            write_str(out,
                "mov rax, 0\n"
                "mov rdi, 0\n"
                "mov rsi, r13\n"
                "mov rdx, 1\n"
                "syscall\n"
            );
        }

        else if (c == '[') {
            int id = label_id++;
            stack[sp++] = id;

            char b[128];
            sprintf(b,
                "L%d:\ncmp byte [r13], 0\nje L%de\n",
                id, id
            );
            write_str(out, b);
        }

        else if (c == ']') {
            int id = stack[--sp];

            char b[128];
            sprintf(b,
                "jmp L%d\nL%de:\n",
                id, id
            );
            write_str(out, b);
        }
    }

    write_str(out,
        "mov rax, 60\n"
        "xor rdi, rdi\n"
        "syscall\n"
    );

    fclose(in);
    fclose(out);

    system("nasm -f elf64 out.asm -o out.o");

    char cmd[256];
    sprintf(cmd, "ld out.o -o %s", output_bin);
    system(cmd);
}
