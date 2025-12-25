#include "string_linked_list.h"

#include <stdlib.h>
#include <stdio.h>

static string_node* node_new(char c) {
    string_node* n = (string_node*)malloc(sizeof(string_node));
    if (!n) return NULL;
    n->ch = c;
    n->next = NULL;
    return n;
}

void sll_init(string_linked_list* s) {
    if (!s) return;
    s->head = NULL;
    s->tail = NULL;
    s->len = 0;
}

string_linked_list* sll_create(void) {
    string_linked_list* s = (string_linked_list*)malloc(sizeof(string_linked_list));
    if (!s) return NULL;
    sll_init(s);
    return s;
}

void sll_clear(string_linked_list* s) {
    if (!s) return;
    string_node* cur = s->head;
    while (cur) {
        string_node* nxt = cur->next;
        free(cur);
        cur = nxt;
    }
    s->head = NULL;
    s->tail = NULL;
    s->len = 0;
}

void sll_destroy(string_linked_list* s) {
    if (!s) return;
    sll_clear(s);
    free(s);
}

int sll_push_back_char(string_linked_list* s, char c) {
    if (!s) return 0;
    string_node* n = node_new(c);
    if (!n) return 0;

    if (!s->head) {
        s->head = s->tail = n;
    } else {
        s->tail->next = n;
        s->tail = n;
    }
    s->len++;
    return 1;
}

/* helper: get node at pos, and prev (optional) */
static int get_node_and_prev(string_linked_list* s, size_t pos, string_node** out_prev, string_node** out_cur) {
    if (!s || pos >= s->len) return 0;
    string_node* prev = NULL;
    string_node* cur = s->head;
    for (size_t i = 0; i < pos; ++i) {
        prev = cur;
        cur = cur->next;
    }
    if (out_prev) *out_prev = prev;
    if (out_cur)  *out_cur  = cur;
    return 1;
}

int sll_insert_char(string_linked_list* s, size_t pos, char c) {
    if (!s) return 0;
    if (pos > s->len) return 0;

    string_node* n = node_new(c);
    if (!n) return 0;

    if (pos == 0) {
        n->next = s->head;
        s->head = n;
        if (s->len == 0) s->tail = n;
        s->len++;
        return 1;
    }

    if (pos == s->len) {
        /* insert at end */
        if (!s->tail) { /* should not happen if len>0, but safe */
            s->head = s->tail = n;
        } else {
            s->tail->next = n;
            s->tail = n;
        }
        s->len++;
        return 1;
    }

    string_node* prev = NULL;
    string_node* cur  = NULL;
    if (!get_node_and_prev(s, pos, &prev, &cur)) {
        free(n);
        return 0;
    }

    prev->next = n;
    n->next = cur;
    s->len++;
    return 1;
}

int sll_delete_char(string_linked_list* s, size_t pos) {
    if (!s) return 0;
    if (pos >= s->len) return 0;

    if (pos == 0) {
        string_node* victim = s->head;
        s->head = victim->next;
        if (s->len == 1) s->tail = NULL;
        free(victim);
        s->len--;
        return 1;
    }

    string_node* prev = NULL;
    string_node* cur  = NULL;
    if (!get_node_and_prev(s, pos, &prev, &cur)) return 0;

    prev->next = cur->next;
    if (cur == s->tail) s->tail = prev;
    free(cur);
    s->len--;
    return 1;
}

int sll_swap_chars(string_linked_list* s, size_t i, size_t j) {
    if (!s) return 0;
    if (i >= s->len || j >= s->len) return 0;
    if (i == j) return 1;

    if (i > j) { size_t t = i; i = j; j = t; }

    string_node* ni = s->head;
    for (size_t k = 0; k < i; ++k) ni = ni->next;

    string_node* nj = ni;
    for (size_t k = i; k < j; ++k) nj = nj->next;

    char tmp = ni->ch;
    ni->ch = nj->ch;
    nj->ch = tmp;
    return 1;
}

int sll_append_cstr(string_linked_list* s, const char* cstr) {
    if (!s || !cstr) return 0;
    for (const char* p = cstr; *p; ++p) {
        if (!sll_push_back_char(s, *p)) return 0;
    }
    return 1;
}

size_t sll_length(const string_linked_list* s) {
    return s ? s->len : 0;
}

int sll_char_at(const string_linked_list* s, size_t pos, char* out) {
    if (!s || !out) return 0;
    if (pos >= s->len) return 0;
    const string_node* cur = s->head;
    for (size_t i = 0; i < pos; ++i) cur = cur->next;
    *out = cur->ch;
    return 1;
}

void sll_print(const string_linked_list* s) {
    if (!s) return;
    const string_node* cur = s->head;
    while (cur) {
        printf("%c", cur->ch);
        cur = cur->next;
    }
}

int sll_reverse(string_linked_list* s) {
    if (!s) return 0;
    if (s->len <= 1) return 1;

    string_node* prev = NULL;
    string_node* cur  = s->head;
    s->tail = s->head;

    while (cur) {
        string_node* nxt = cur->next;
        cur->next = prev;
        prev = cur;
        cur = nxt;
    }

    s->head = prev;
    return 1;
}

int sll_reverse_preserve_word_lengths(string_linked_list* s) {
    if (!s) return 0;
    if (s->len == 0) return 1;

    /* count non-space chars */
    size_t letters = 0;
    for (string_node* cur = s->head; cur; cur = cur->next) {
        if (cur->ch != ' ') letters++;
    }

    if (letters <= 1) return 1;

    char* buf = (char*)malloc(letters);
    if (!buf) return 0;

    /* collect non-space chars */
    size_t idx = 0;
    for (string_node* cur = s->head; cur; cur = cur->next) {
        if (cur->ch != ' ') buf[idx++] = cur->ch;
    }

    /* write back reversed into non-space positions */
    size_t r = letters;
    for (string_node* cur = s->head; cur; cur = cur->next) {
        if (cur->ch != ' ') {
            cur->ch = buf[--r];
        }
    }

    free(buf);
    return 1;
}
