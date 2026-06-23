#ifndef CODEGEN_H
#define CODEGEN_H

#include <stdio.h>

void emit_header(FILE *out);
void emit_add(FILE *out, int n);
void emit_sub(FILE *out, int n);
void emit_right(FILE *out, int n);
void emit_left(FILE *out, int n);
void emit_output(FILE *out);
void emit_input(FILE *out);
void emit_loop_start(FILE *out, int id);
void emit_loop_end(FILE *out, int id);
void emit_exit(FILE *out);

#endif
