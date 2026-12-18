/*
 * codegen.h
 * Phase 6: Target code generation (x86-64 assembly, GNU assembler syntax).
 */
#ifndef CODEGEN_H
#define CODEGEN_H

#include <stdio.h>

#define TARGET_WINDOWS 0
#define TARGET_LINUX   1

void generate_asm(FILE *out, int target);

#endif
