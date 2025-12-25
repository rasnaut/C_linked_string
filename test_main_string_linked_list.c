#include "string_linked_list.h"

#include <stdio.h>
#include <string.h>

#define CHECK(cond) do { \
    if (!(cond)) { \
        printf("TEST FAILED: %s (line %d)\n", #cond, __LINE__); \
        return 1; \
    } \
} while (0)

static int to_cstr(const string_linked_list* s, char* out, size_t cap) {
    if (!s || !out || cap == 0) return 0;
    if (s->len + 1 > cap) return 0;
    size_t i = 0;
    for (const string_node* cur = s->head; cur; cur = cur->next) out[i++] = cur->ch;
    out[i] = '\0';
    return 1;
}

int main(void) {
    string_linked_list s;
    sll_init(&s);

    CHECK(sll_length(&s) == 0);
    CHECK(sll_append_cstr(&s, "abc"));
    CHECK(sll_length(&s) == 3);

    char c;
    CHECK(sll_char_at(&s, 0, &c) && c == 'a');
    CHECK(sll_char_at(&s, 2, &c) && c == 'c');
    CHECK(!sll_char_at(&s, 3, &c));
    printf("sll_append_cstr tests passed\n");

    CHECK(sll_insert_char(&s, 1, 'X')); /* aXbc */
    CHECK(sll_length(&s) == 4);

    CHECK(sll_delete_char(&s, 2)); /* aXc */
    CHECK(sll_length(&s) == 3);

    CHECK(sll_swap_chars(&s, 0, 2)); /* cXa */
    char buf[128];
    CHECK(to_cstr(&s, buf, sizeof(buf)));
    CHECK(strcmp(buf, "cXa") == 0);
    printf("insert, delete, swap tests passed\n");

    CHECK(sll_reverse(&s)); /* aXc */
    CHECK(to_cstr(&s, buf, sizeof(buf)));
    CHECK(strcmp(buf, "aXc") == 0);
    printf("simple reverse test passed\n");

    sll_clear(&s);
    CHECK(sll_append_cstr(&s, "Was it a car or a cat I saw"));
    CHECK(sll_reverse_preserve_word_lengths(&s));
    CHECK(to_cstr(&s, buf, sizeof(buf)));
    CHECK(strcmp(buf, "was It a car or a cat i saW") == 0);
    printf("special reverse test passed\n");

    sll_clear(&s);
    CHECK(sll_append_cstr(&s, ""));
    CHECK(sll_reverse_preserve_word_lengths(&s));
    CHECK(sll_length(&s) == 0);

    sll_clear(&s);
    puts("ALL TESTS PASSED");
    return 0;
}
