/*
 * semantic.h
 * Phase 3: Semantic analysis (scope checking, type checking, type coercion).
 */
#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"

extern int semantic_errors;
extern int semantic_warnings;

void analyze_program(Node *root);

#endif
