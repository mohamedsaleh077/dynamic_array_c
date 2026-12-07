# Dynamic Sized Array for C (DSA) 
aka Vectors in C++

simple and fast library to create an auto sized array for any datatype

Example:
```c
    DArray_t* my_arr = DArr_new(sizeof(char), 1);
    
    char a = 'a', b = 'd';

    DArr_insert(my_arr, &a); 
    DArr_insert(my_arr, &b); 

    DArr_set_idx(my_arr, &e, 3);

    DArr_pop(my_arr);
    DArr_remove(my_arr, 0);

    DArr_insert(my_arr, &b);

    DArr_free(my_arr);
```

for more details about usage, read the documentation in the header file `DArray.h` or
the full docs: https://mohamedsaleh077.github.io/dynamic_array_c