#ifndef STRING_LINKED_LIST_H
#define STRING_LINKED_LIST_H

#include <stddef.h>  // size_t

typedef struct string_node {
    char ch;
    struct string_node* next;
} string_node;

typedef struct string_linked_list {
    string_node* head;
    string_node* tail;
    size_t len;
} string_linked_list;

/* init / destroy */
void sll_init(string_linked_list* s);
string_linked_list* sll_create(void);
void sll_clear(string_linked_list* s);
void sll_destroy(string_linked_list* s);

/* basic ops */
int  sll_push_back_char(string_linked_list* s, char c);
int  sll_insert_char(string_linked_list* s, size_t pos, char c); /* pos in [0..len] */
int  sll_delete_char(string_linked_list* s, size_t pos);          /* pos in [0..len-1] */
int  sll_swap_chars(string_linked_list* s, size_t i, size_t j);   /* swap by positions */
int  sll_append_cstr(string_linked_list* s, const char* cstr);

/* queries */
size_t sll_length(const string_linked_list* s);
int    sll_char_at(const string_linked_list* s, size_t pos, char* out);

/* printing */
void sll_print(const string_linked_list* s);

/* reverse */
int sll_reverse(string_linked_list* s);

/*
 * Special reverse:
 * - take all NON-space characters, reverse their order
 * - put them back preserving spaces positions (thus word lengths preserved)
 * Example:
 * "Was it a car or a cat I saw"
 * -> "was It a car or a cat i saW"
 */
int sll_reverse_preserve_word_lengths(string_linked_list* s);

#endif /* STRING_LINKED_LIST_H */
