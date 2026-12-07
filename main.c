#include "./DArray.h"
#include <stddef.h>
#include <stdio.h>

void print_arr(DArray_t* my_arr)
{
    if(my_arr == NULL){
        return;
    }

    printf("[ ");
    for(size_t i = 0; i < my_arr->nmemb; i++){
        char tmp;
        DArr_get_value(my_arr, i, &tmp);
        if(tmp == 0){
            printf("_, ");
            continue;
        }
        printf("%c, ", tmp);
    }
    printf(" ] nmemb: %zu, filled: %zu smemb: %zu\n", 
        my_arr->nmemb, my_arr->filled, my_arr->smemb);
}

int main(void)
{
    DArray_t* my_arr = DArr_new(sizeof(char), 1);
    
    char a = 'a', b = 'd', c = 'x', d = 'z', e = 'y';

    print_arr(my_arr);
    DArr_insert(my_arr, &a); // 1 -> 2
    print_arr(my_arr);
    DArr_insert(my_arr, &b); // 2 -> 
    DArr_insert(my_arr, &c); // 3
    DArr_insert(my_arr, &d); // 4
    DArr_insert(my_arr, &e); // 5
    print_arr(my_arr);

    DArr_remove(my_arr, 3); // remove 1 ?
    print_arr(my_arr);
    
    DArr_pop(my_arr);
    print_arr(my_arr);

    // DArr_remove(my_arr, 0); // remove 2 ?
    // DArr_pop(my_arr);
    DArr_set_idx(my_arr, &e, 3);
    print_arr(my_arr);

    DArr_remove(my_arr, 0); // remove 1 ?
    print_arr(my_arr);

    DArr_pop(my_arr);
    print_arr(my_arr);

    DArr_remove(my_arr, 0); // remove 1 ?
    print_arr(my_arr);

    DArr_insert(my_arr, &d); // 5
    print_arr(my_arr);

    DArr_free(my_arr);

    return 0;
}