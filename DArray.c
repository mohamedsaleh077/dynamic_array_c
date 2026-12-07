#include "./DArray.h"
#include <string.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

DArray_t* DArr_new(size_t smemb, uint nmemb){
    if(nmemb <= 0 || smemb <= 0){
        DARR_LOG("Can't create a new instance with size less than 1.\n");
        return NULL;
    }

    DArray_t* darray = calloc(1, sizeof(DArray_t));

    if(darray == NULL) {
        DARR_LOG("Failed to allocate a new instance.\n");
        return NULL;
    }
    
    darray->array = calloc(nmemb, smemb);

    if(darray->array == NULL){
        DARR_LOG("Failed to allocate the array, freeing the instance.\n");
        free(darray);
        darray = NULL;
        return NULL;
    }

    darray->filled = 0;
    darray->smemb = smemb;
    darray->nmemb = nmemb;

    return darray;
}

void* DArr_resize(DArray_t* darray, uint size)
{
    if (darray == NULL) {
        DARR_LOG("DArray_t cannot be NULL\n");
        return NULL;
    }

    if(size == 0){
        DARR_LOG("Filed to resize not nothing!");
        return NULL;
    }

    size_t new_size = size * darray->smemb;

    void* new_arr = realloc(darray->array, new_size);

    if(new_arr == NULL){
        DARR_LOG("Failed to reallocate the array. out of memory\n");
        return NULL;
    }

    return new_arr;
}

int DArr_expand(DArray_t* darray)
{
    if (darray == NULL) {
        DARR_LOG("DArray_t cannot be NULL\n");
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
        DARR_LOG("DArray_t cannot be null\n");
        return 2;
    }

    if(size <= 0) {
        DARR_LOG("You can not make something of nothing! free the array if you want\n");
        return 3;
    }

    void* new_arr = DArr_resize(darray, size);
    if(new_arr == NULL) return 1;

    darray->array = new_arr;
    darray->nmemb = size;
    if (darray->filled > size) darray->filled = size;

    return 0;
}

int DArr_insert(DArray_t* darray, const void* src)
{
    if(darray == NULL || src == NULL) {
        DARR_LOG("DArray_t or src cannot be null\n");
        return 2;
    }

    if((darray->filled + 1) > darray->nmemb){
        if(DArr_expand(darray) != 0) {
            DARR_LOG("Failed to insert, no enough space!\n");
            return 1;
        }
    }
    
    void* dist = (char* )darray->array + (darray->filled * darray->smemb);
    memcpy(dist, src, darray->smemb);
    
    darray->filled++;

    return 0;
}

int DArr_set_idx(DArray_t* darray, const void* src, uint idx)
{
    if(darray == NULL || src == NULL) {
        DARR_LOG("DArray_t or src cannot be null\n");
        return 2;
    }

    if(idx >= darray->nmemb){
        DARR_LOG("Failed to insert, index doesn't exists!\n");
        return 3;
    }

    void* dist = (char *)darray->array + (idx * darray->smemb);
    memcpy(dist, src, darray->smemb);

    if(idx >= darray->filled){
        darray->filled = idx + 1;
    }

    return 0;
}

int DArr_pop(DArray_t* darray)
{
    if(darray == NULL) {
        DARR_LOG("DArray_t cannot be null\n");
        return 2;
    }

    if(darray->filled == 0) return 0;

    void* dist = (char *)darray->array + ((darray->filled - 1) * darray->smemb);
    memset(dist, 0, darray->smemb);

    darray->filled--;

    return 0;
}

int DArr_remove(DArray_t* darray, uint idx)
{
    if(darray == NULL) {
        DARR_LOG("DArray_t cannot be null\n");
        return 2;
    }

    if(idx >= darray->nmemb){
        DARR_LOG("index is greater than the maximum size, removal aborted\n");
        return 3;
    }

    if(idx >= darray->filled){
        DARR_LOG("This index is already free\n");
        return 0;
    }

    if(idx == (darray->filled - 1)){
        DArr_pop(darray);
        return 0;
    }

    if(idx < darray->filled){
        void* src = (char *)darray->array + ((idx + 1) * darray->smemb);
        void* dist = (char *)darray->array + (idx * darray->smemb);
        size_t s = (darray->filled - (idx + 1)) * darray->smemb;
        memmove(dist, src, s);
        DArr_pop(darray);
    }

    return 0;
}

void DArr_get_value(const DArray_t* darray, uint idx, void* dist)
{
    if(darray == NULL || dist == NULL){
        DARR_LOG("DArray  or dist can not be NULL\n");
        return;
    }

    if(idx >= darray->nmemb){
        DARR_LOG("out of bounds\n");
        return;
    }

    void* src = (char* )darray->array + (idx * darray->smemb);
    memcpy(dist, src, darray->smemb);
}

void DArr_free(DArray_t* darray)
{
    if(darray == NULL) return;
    free(darray->array);
    free(darray);
    darray = NULL;
}