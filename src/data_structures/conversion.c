#include "array.h"
#include "conversion.h"
#include "linked_list.h"

#include <stdlib.h>

ArrayInt to_array_int(LinkedList *list) {
    size_t len = ll_length(list);
    int* nums = malloc(len * sizeof(*nums));
    int idx = 0;
    while (list != NULL) {
        nums[idx] = *(int *)list->val;
        list = list->next;
        ++idx;
    }

    ArrayInt output = (ArrayInt) {
        .length = len,
        .data = nums
    };
    reverse_in_place(&output);
    return output;
}
