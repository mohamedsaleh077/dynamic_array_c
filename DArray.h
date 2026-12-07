/**
* @file DArray.h
* @brief A simple and fast library to create a dynamic sized array in C
* - Array is allocated in heap using `calloc` so you can use anytime in your program
* - Array changes its size dynamicly
* - accept anytype, it is depending on the size of each member to calculate the offset
* Just download and include in your code!
*
* @warning it is not either a thread safe or memory safe, you have to free your allocations
* and manage your threads!
*
* @author Mohammed Saleh
* @version 1.0
* @copyright AGPLv3 License - Free for all.
*/
#ifndef DArray_t_H
#define DArray_t_H

#include <stdlib.h>
#include <stdio.h>

/**
* @def DARR_LOG(fmt, ...)
* @brief printing debugging logs when DEBUGGING flage is enabled, otherwise returns null
*/
#ifdef DEBUGGING
    #define DARR_LOG(fmt, ...) printf(fmt, ##__VA_ARGS__)
#else
    #define DARR_LOG(fmt, ...) ((void)0)
#endif

/**
* @struct DArray_t
* @brief struct holds all needed metadata for the array
*/ 
typedef struct{
    void* array; /**< pointer for the array heap */
    size_t filled; /**< the next index to store in, 
                        last used index, its more than the last index by 1 */
    size_t nmemb; /**< number of members (capcity) */
    size_t smemb; /**< size of members (size of each member) */
} DArray_t; 

/**
* @brief DArr_new creates new array
*
* allocate a new dynamic array, This function allocates two heaps,
* one for the struct and the second is for the array itself.
*
* @param nmemb (n members) capcity of the Array, must be > 0.
* @param smemb (size member) size of each member, must be > 0, use builtin `sizeof` with 
* the datatype that you will store inside the array, change of the size will lead to unexpected errors
* or behaviors, since it is used to calculate the offset.
* @return Pointer of the struct heap, the struct itself have the address of the array inside ->array.
* @warning this struct is being allocated into the memory and must be freed when not needed
*/
DArray_t* DArr_new(size_t nmemb, size_t smemb);

/**
* @brief DArr_resize resize the array, doesn't affect the struct
*
* used by `DArr_expand` and `DArr_collapse` for calling realloc, you wont need to use it.
*
* @param darray address of the Dynamic array that you want to resize.
* @param size a size_t of the new amount of members, 
* it will calculate the size using `smemb` to get it into bytes.
* @returns the new array address or NULL if failed
* @warning it is not returning the struct, it returns void* of the new reallocated array
*/
void* DArr_resize(DArray_t* darray, size_t size);

/**
* @brief DArr_expand doubles the size of the array
*
* expands the array with the double, so it will give a runtime complexity O(1) most of the time
*
* @param darray address of the Dynamic array that you want to expand.
* @returns 0 if success, 1 if reallocation failed or out of memory, 2 if darray isc null.
*/
int DArr_expand(DArray_t* darray);

/**
* @brief DArr_collapse reduce the size by a specific size
*
* collapse the array with a specific size
*
* @param darray address of the Dynamic array that you want to collapse.
* @param size the new amount of members (nmemb)
* @returns 0 if success, 1 if size => nmemb, 2 if darray is null, 3 if the new size <= 0.
*/
int DArr_collapse(DArray_t* darray, size_t size);

/**
* @brief DArr_insert inserts item at the end
*
* Inserts a new member at the end of the array, if there is no space it will expand.
* if the array was [0, 1, 2, empty, empty], it will be [0, 1, 2, 3, empty]
* but if it was [0, 1, 2, empty, 3] it will be [0, 1, 2, empty, 3, 4]
*
* @note empty is just 0x0 at the memory
* @param darray address of the Dynamic array that you want to insert in.
* @param src a const void* of the new member to copy its value, it is const to prevent any changes
* @returns 0 if success, 1 if reallocation failed or out of memory, 2 if darray or src is null
*/
int DArr_insert(DArray_t* darray, const void* src);

/**
* @brief DArr_set_idx set value to specific index
*
* @param darray address of the Dynamic array that you want to change its member value.
* @param src a const void* of the new member to copy its value, it is const to prevent any changes
* @param idx it is a size_t (unsigned long) index to set the new value
* @returns 0 if success, 2 if darray or src is null, 3 if the index is out of bounds or less than 0. 
*/
int DArr_set_idx(DArray_t* darray, const void* src, size_t idx);

/**
* @brief DArr_pop pop last item
*
* @note removing is just setting 0x0 at the memory
*
* @param darray address of the Dynamic array that you want to pop.
* @returns 0 if success or filled = 0 so nothing to pop! 2 if darray is null
*/
int DArr_pop(DArray_t* darray);

/**
* @brief DArr_remove removes specific index
*
* this will remove the value stored in the specific index, then copy all data next
* to it to its place then pop the last item.
* example: [1, 2, 3, 4] if we removed the 2ed idx, we got [1, 2, 4, 0].
* it will shift the array addresses and will collapse if the filled items is equal or
* less than the 1/4 of thetotal nmemb. it will collapse to the half of its size.
*
* @note removing is just setting 0x0 at the memory
* @param darray address of the Dynamic array that you want to remove from.
* @param idx it is a size_t (unsigned long) index of the value to be removed
* @returns 0 if success or this index is already free,
* 2 if darray is null, 3 if the index is out of bounds or less than 0. 
*/
int DArr_remove(DArray_t* darray, size_t idx);

/**
* @brief DArr_get_value get value by index
*
* @param darray address of the Dynamic array that you want to retrieve value from.
* @param idx it is a size_t (unsigned long) index of the value to be removed.
* @param dist a const void* of the dist to store value into.
* @returns 0 if success or this index is already free,
* 2 if darray or dist is null, 3 if the index is out of bounds or less than 0. 
*/
int DArr_get_value(const DArray_t* darray, size_t idx, void* dist);

/**
* @brief DArr_free free allocated memory
*
* @param darray address of the Dynamic array that you want to free.
*/
void DArr_free(DArray_t* darray);

#endif