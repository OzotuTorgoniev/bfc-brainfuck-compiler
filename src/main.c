#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "codegen.h"

#define MAX_LOOP 10000

static int stack[MAX_LOOP];
static int sp = 0;
static int lid = 0;

static char *load_file(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return NULL;

    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    rewind(f);

    char *buf = malloc(sz + 1);
    fread(buf, 1, sz, f);
    buf[sz] = 0;

    fclose(f);
    return buf;
}

void compile(const char *input_file, const char *output_bin) {
    char *src = load_file(input_file);
    if (!src) return;

    FILE *out = fopen("out.asm", "w");

    emit_header(out);

    for (int i = 0; src[i]; i++) {

        if (src[i] == ';') {
            while (src[i] && src[i] != '\n') i++;
        }

        else if (src[i] == '+') {
            int n = 1;
            while (src[i+1] == '+') { n++; i++; }
            emit_add(out, n);
        }

        else if (src[i] == '-') {
            int n = 1;
            while (src[i+1] == '-') { n++; i++; }
            emit_sub(out, n);
        }

        else if (src[i] == '>') {
            int n = 1;
            while (src[i+1] == '>') { n++; i++; }
            emit_right(out, n);
        }

        else if (src[i] == '<') {
            int n = 1;
            while (src[i+1] == '<') { n++; i++; }
            emit_left(out, n);
        }

        else if (src[i] == '.') {
            emit_output(out);
        }

        else if (src[i] == ',') {
            emit_input(out);
        }

        else if (src[i] == '[') {
            int id = lid++;
            stack[sp++] = id;
            emit_loop_start(out, id);
        }

        else if (src[i] == ']') {
            int id = stack[--sp];
            emit_loop_end(out, id);
        }
    }

    emit_exit(out);

    fclose(out);
    free(src);

    system("nasm -f elf64 out.asm -o out.o");

    char cmd[256];
    snprintf(cmd, sizeof(cmd), "ld out.o -o %s/%s", ".", output_bin);
    system(cmd);

    system("rm -f out.asm out.o");
}

static void print_help(const char *prog) {
    printf(
        "Brainfuck Compiler (bfc)\n"
        "\n"
        "Usage:\n"
        "    %s <input.bf> <output>\n"
        "\n"
        "Options:\n"
        "    -h, --help      Show this help message\n"
        "    -v, --version   Show compiler version\n"
        "\n"
        "Examples:\n"
        "    bfc hello.bf hello\n"
        "    bfc examples/hello.bf hello\n"
        "\n"
        "Comments:\n"
        "    This compiler supports comments using ';'.\n"
        "    Everything after ';' until the end of the line is ignored.\n",
        prog
    );
}

int main(int argc, char **argv) {

    if (argc == 2) {

        if (!strcmp(argv[1], "-h") ||
            !strcmp(argv[1], "--help")) {

            print_help(argv[0]);
            return 0;
        }

        if (!strcmp(argv[1], "-v") ||
            !strcmp(argv[1], "--version")) {

            puts("bfc 1.0.1");
            return 0;
        }
    }

    if (argc != 3) {
        print_help(argv[0]);
        return 1;
    }

    compile(argv[1], argv[2]);
    return 0;
}
