#include "main.h"

#define MAX_STACK 500

/* Stack to track line numbers of unmatched opening braces */
typedef struct {
    int lines[MAX_STACK];
    int top;
} Stack;

void stack_init(Stack *s) { s->top = -1; }
int  stack_empty(Stack *s) { return s->top < 0; }
void stack_push(Stack *s, int line) { if (s->top < MAX_STACK - 1) s->lines[++s->top] = line; }
int  stack_pop(Stack *s)  { return (s->top >= 0) ? s->lines[s->top--] : -1; }
int  stack_peek(Stack *s) { return (s->top >= 0) ? s->lines[s->top]  : -1; }

void brace(char *filename)
{
    FILE *fp;
    char ch;
    int  line = 1;
    int  errors = 0;

    Stack round_stack, curly_stack, square_stack;
    stack_init(&round_stack);
    stack_init(&curly_stack);
    stack_init(&square_stack);

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("\033[0;31mError: Cannot open file '%s'\033[0m\n", filename);
        return;
    }

    while ((ch = fgetc(fp)) != EOF) {

        /* ── Track line numbers ─────────────────────────── */
        if (ch == '\n') {
            line++;
            continue;
        }

        /* ── Skip single-line comments (//) ─────────────── */
        if (ch == '/') {
            char next = fgetc(fp);
            if (next == '/') {
                /* consume rest of line */
                while ((ch = fgetc(fp)) != EOF && ch != '\n');
                line++;
                continue;
            } else if (next == '*') {
                /* multi-line comment: consume until closing */
                char prev = '\0';
                while ((ch = fgetc(fp)) != EOF) {
                    if (ch == '\n') line++;
                    if (prev == '*' && ch == '/') break;
                    prev = ch;
                }
                continue;
            } else {
                ungetc(next, fp); /* put back, it's just a divide operator */
            }
        }

        /* ── Skip double-quoted string literals ──────────── */
        if (ch == '"') {
            while ((ch = fgetc(fp)) != EOF) {
                if (ch == '\n') { line++; break; } /* unterminated string */
                if (ch == '\\') { fgetc(fp); }     /* skip escaped char   */
                else if (ch == '"') { break; }      /* closing quote       */
            }
            continue;
        }

        /* ── Skip single-quoted character literals ───────── */
        /*    e.g.  '('  '['  '\n'  should NOT be counted     */
        if (ch == '\'') {
            while ((ch = fgetc(fp)) != EOF) {
                if (ch == '\n') { line++; break; }  /* malformed literal   */
                if (ch == '\\') { fgetc(fp); }      /* skip escape char    */
                else if (ch == '\'') { break; }      /* closing quote       */
            }
            continue;
        }

        /* ── Brace matching ──────────────────────────────── */
        switch (ch) {

            /* ---------- Round brackets  ( ) ---------- */
            case '(':
                stack_push(&round_stack, line);
                break;

            case ')':
                if (stack_empty(&round_stack)) {
                    printf("\033[0;31mError: Unexpected ')' at line %d (no matching '(')\033[0m\n", line);
                    errors++;
                } else {
                    stack_pop(&round_stack);
                }
                break;

            /* ---------- Curly braces  { } ----------- */
            case '{':
                stack_push(&curly_stack, line);
                break;

            case '}':
                if (stack_empty(&curly_stack)) {
                    printf("\033[0;31mError: Unexpected '}' at line %d (no matching '{')\033[0m\n", line);
                    errors++;
                } else {
                    stack_pop(&curly_stack);
                }
                break;

            /* ---------- Square brackets  [ ] --------- */
            case '[':
                stack_push(&square_stack, line);
                break;

            case ']':
                if (stack_empty(&square_stack)) {
                    printf("\033[0;31mError: Unexpected ']' at line %d (no matching '[')\033[0m\n", line);
                    errors++;
                } else {
                    stack_pop(&square_stack);
                }
                break;
        }
    }

    fclose(fp);

    /* ── Report unclosed braces ──────────────────────────── */
    while (!stack_empty(&round_stack)) {
        printf("\033[0;31mError: Unclosed '(' opened at line %d\033[0m\n", stack_pop(&round_stack));
        errors++;
    }
    while (!stack_empty(&curly_stack)) {
        printf("\033[0;31mError: Unclosed '{' opened at line %d\033[0m\n", stack_pop(&curly_stack));
        errors++;
    }
    while (!stack_empty(&square_stack)) {
        printf("\033[0;31mError: Unclosed '[' opened at line %d\033[0m\n", stack_pop(&square_stack));
        errors++;
    }

    if (errors == 0) {
        printf("\033[0;32mBrace check passed: all brackets are matched.\033[0m\n");
    }
}
