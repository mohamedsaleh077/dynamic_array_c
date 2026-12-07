#include "./DArray.h"
#include <stdio.h>

int main(void)
{
    DArray_t* my_arr = DArr_new(sizeof(int), 3);

    int a = 0, b = 2, c = 3, d = 4, e = 5;
    DArr_insert(my_arr, &a);
    DArr_insert(my_arr, &b);
    DArr_insert(my_arr, &c);
    DArr_insert(my_arr, &d);
    DArr_insert(my_arr, &e);

    printf("[ ");
    for(int i = 0; i < 5; i++){
        int tmp;
        DArr_get_value(my_arr, i, &tmp);
        printf("%d, ", tmp);
    }
    printf(" ]\n");

    return 0;
}