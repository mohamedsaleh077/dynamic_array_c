#ifndef DArray_t_H
#define DArray_t_H

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdbool.h>

// #define DEBUGGING

#ifdef DEBUGGING
    #define DARR_LOG(fmt, ...) printf(fmt, ##__VA_ARGS__)
#else
    #define DARR_LOG(fmt, ...) ((void)0)
#endif

typedef struct{
    void* array; 
    uint filled; // the next index to store in, last used point
    uint nmemb; // number of members (capcity)
    size_t smemb; // size of members (size of each member)
} DArray_t; // Dynamic Array

DArray_t* DArr_new(size_t nmemb, uint size);

void* DArr_resize(DArray_t* DArray_t, uint size);

int DArr_expand(DArray_t* DArray_t);
int DArr_collapse(DArray_t* DArray_t, uint size);

int DArr_insert(DArray_t* darray, const void* src);
int DArr_set_idx(DArray_t* darray, const void* src, uint idx);

int DArr_pop(DArray_t* darray);
int DArr_remove(DArray_t* darray, uint idx);

void DArr_get_value(const DArray_t* darray, uint idx, void* dist);
void DArr_free(DArray_t* darray);

#endif