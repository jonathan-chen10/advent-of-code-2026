#include "linked_list.h"

#include <stdlib.h>

LinkedList *ll_build(void *car, LinkedList *cdr) {
    LinkedList *out = malloc(sizeof(*out));
    out->val = car;
    out->next = cdr;
    return out;
}

void ll_free(LinkedList *ll) {
    if (ll == NULL) return;
    if (ll->next != NULL) ll_free(ll->next);
    free(ll->val);
    free(ll);
}

size_t ll_length(LinkedList *list) {
    if (list == NULL) return 0;
    return 1 + ll_length(list->next);
}
