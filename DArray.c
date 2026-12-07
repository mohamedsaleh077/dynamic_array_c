#include "./DArray.h"
#include <string.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#ifdef DEBUGGING
    #define LOG(fmt, ...) printf(fmt, ##__VA_ARGS__)
#else
    #define LOG(fmt, ...) ((void)0)
#endif


DArray_t* DArr_new(size_t smemb, uint nmemb){
    DArray_t* darray = calloc(1, sizeof(DArray_t));

    if(darray == NULL) {
        LOG("Failed to allocate a new instance.");
        return NULL;
    }

    darray->array = calloc(nmemb, smemb);
    if(darray->array == NULL){
        LOG("Failed to allocate the array, freeing the instance.");
        free(darray);
        darray = NULL;
        return NULL;
    }

    darray->filled = 0;
    darray->nmemb = nmemb;
    darray->smemb = smemb;

    return darray;
}

void* DArr_resize(DArray_t* darray, uint size)
{
    size_t new_size = size * darray->smemb;
    if(new_size == 0) new_size = 2;
    void* new_arr = realloc(darray->array, new_size);

    if(new_arr == NULL){
        LOG("Failed to reallocate the array. out of memory");
        return NULL;
    }

    return new_arr;
}

int DArr_expand(DArray_t* darray)
{
    if (darray == NULL) {
        LOG("DArray_t cannot be NULL");
        return 2;
    }

    void* new_arr = DArr_resize(darray, darray->nmemb * 2);
    if(new_arr == NULL) return 1;

    darray->array = new_arr;
    darray->nmemb *= 2;

    return 0;
}

int DArr_collapse(DArray_t* darray, uint size)
{
    if(darray == NULL) {
        LOG("DArray_t cannot be null");
        return 2;
    }

    if(darray->nmemb == 0) {
        LOG("n members of this array is zero, we can not collapse anymore!");
        return 3;
    }

    void* new_arr = DArr_resize(darray, size);
    if(new_arr == NULL) return 1;

    darray->array = new_arr;
    darray->nmemb = size;
    if (darray->filled > size) darray->filled = size;

    return 0;
}

int DArr_insert(DArray_t* darray, void* src)
{
    if(darray == NULL) {
        LOG("DArray_t cannot be null");
        return 2;
    }

    if((darray->filled + 1) >= darray->nmemb){
        if(DArr_expand(darray) != 0) {
            LOG("Failed to insert, no enough space!");
            return 1;
        }
    }

    void* dist = darray->array + (darray->filled * darray->smemb);
    memcpy(dist, src, darray->smemb);

    darray->filled++;

    return 0;
}

int DArr_set_idx(DArray_t* darray, void* src, uint idx)
{
    if(darray == NULL) {
        LOG("DArray_t cannot be null");
        return 2;
    }

    if(idx > darray->nmemb){
        LOG("Failed to insert, index doesn't exists!");
        return 3;
    }

    void* dist = darray->array + (idx * darray->smemb);
    memcpy(dist, src, darray->smemb);

    darray->filled++;

    return 0;
}

int DArr_pop(DArray_t* darray)
{
    if(darray == NULL) {
        LOG("DArray_t cannot be null");
        return 2;
    }

    void* dist = darray->array + (darray->filled * darray->smemb);
    memset(dist, 0, darray->smemb);

    darray->filled--;

    return 0;
}

int DArr_remove(DArray_t* darray, uint idx)
{
    if(darray == NULL) {
        LOG("DArray_t cannot be null");
        return 2;
    }

    if(idx > darray->nmemb){
        LOG("index is greater than the maximum size, removal aborted");
        return 3;
    }

    if(idx > darray->filled){
        LOG("This index is already free");
        return 0;
    }

    
    if(idx == darray->filled){
        DArr_pop(darray);
        return 0;
    }

    if(idx < darray->filled){
        void* src = darray->array + ((idx + 1) * darray->smemb);
        void* dist = darray->array + (idx * darray->smemb);
        size_t s = (darray->filled - idx) * darray->smemb;
        memcpy(dist, src, s);
    }

    return 0;
}

void DArr_get_value(DArray_t* darray, uint idx, void* dist)
{
    void* src = darray->array + (idx * darray->smemb);
    memcpy(dist, src, darray->smemb);
}

void DArr_free(DArray_t* darray)
{
    if(darray == NULL) return;
    free(darray->array);
    free(darray);
    darray = NULL;
}