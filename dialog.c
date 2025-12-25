#include "dialog.h"
#include "string_linked_list.h"

#include <stdio.h>
#include <stdlib.h>

static void flush_until_newline(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard */
    }
}

/* Read one command character: skips \n/\r, returns 1 if ok, 0 if EOF */
static int read_cmd_char(char* out) {
    int c;
    do {
        c = getchar();
        if (c == EOF) return 0;
    } while (c == '\n' || c == '\r');

    *out = (char)c;

    /* If user typed more than one char then Enter, flush rest of line */
    flush_until_newline();
    return 1;
}

/* Read one character to add: reads first non-newline char, returns 1 if ok */
static int read_one_char_to_add(char* out) {
    int c;
    do {
        c = getchar();
        if (c == EOF) return 0;
    } while (c == '\n' || c == '\r');

    *out = (char)c;

    /* flush rest of line */
    flush_until_newline();
    return 1;
}

static void print_actions_menu(void) {
    printf("\n=== Actions ===\n");
    printf("a - add one char\n");
    printf("p - print string\n");
    printf("r - reverse string\n");
    printf("s - special reverse (preserve word lengths)\n");
    printf("q - quit\n");
    printf("> ");
}

void dialog_run(void) {
    string_linked_list* s = sll_create();
    if (!s) {
        printf("Error: allocation failed.\n");
        return;
    }

    /* Stage 1: input string char-by-char, immediately appended */
    printf("Enter a string by char (finish with Enter):\n");
    while(1) {
        int c = getchar();
        if (c == EOF) {
            /* treat EOF as end input */
            break;
        }
        if (c == '\r') {
            /* ignore CR (Windows line endings) */
            continue;
        }
        if (c == '\n') {
            /* end of input line */
            break;
        }
        if (!sll_push_back_char(s, (char)c)) {
            printf("Error: failed to append char.\n");
            sll_destroy(s);
            return;
        }
    }

    /* Stage 2: actions loop */
    for (;;) {
        char cmd = '\0';
        print_actions_menu();
        if (!read_cmd_char(&cmd)) {
            printf("\nEOF received. Exiting.\n");
            break;
        }

        if (cmd == 'q' || cmd == 'Q') {
            break;
        } else if (cmd == 'a' || cmd == 'A') {
            char ch;
            printf("Enter char to add: ");
            if (!read_one_char_to_add(&ch)) {
                printf("\nEOF received. Exiting.\n");
                break;
            }
            if (!sll_push_back_char(s, ch)) {
                printf("Error: failed to append char.\n");
            }
        } else if (cmd == 'p' || cmd == 'P') {
            printf("String: \"");
            sll_print(s);
            printf("\"\n");
        } else if (cmd == 'r' || cmd == 'R') {
            if (!sll_reverse(s)) {
                printf("Error: reverse failed.\n");
            } else {
                printf("Done.\n");
            }
        } else if (cmd == 's' || cmd == 'S') {
            if (!sll_reverse_preserve_word_lengths(s)) {
                printf("Error: special reverse failed.\n");
            } else {
                printf("Done.\n");
            }
        } else {
            printf("Unknown command: '%c'\n", cmd);
        }
    }

    sll_destroy(s);
    printf("Bye.\n");
}
