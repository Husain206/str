#ifndef STR_H
#define STR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <stdint.h>
/*
* tired of always having to use char* 
* & worrying about nul-tering it?
* or all the fixed size([69]) or *
* and all that bullshit?
* yes? me too!
* so just use this smol dynamic str lib
* or make your own :"D
***********************************
*           fuck char*            *
***********************************
*/

typedef struct str {
    uint8_t* data;
    uint32_t size; // bytes excluding nul
    uint32_t cap;  // total bytes allocated including nul-ter
} str;

typedef struct {
  const uint8_t* data;
  uint32_t len;   
} str_slice;


// not the best but go with it
// something goes wrnwrn program goes crcr hahaha...
static void xmalloc(void* ptr){
    if(!ptr){
    perror("malloc failed");
    exit(0);
  }
}

static str str_lit(const uint8_t* buffer){
  uint32_t size = (uint32_t)strlen((char*)buffer);
  uint32_t cap = size + 1;

  uint8_t* data = (uint8_t*)malloc(cap);
  xmalloc(data);

  memcpy(data, buffer, size + 1);
  
  return (str){data, size, cap};
}

static void reserve(str* s, uint32_t new_cap){
  if(new_cap <= s->cap) return;

  uint32_t cap = s->cap ? s->cap : 1;
  while(new_cap > cap) cap *= 2;

  uint8_t* newBuff = (uint8_t*)realloc(s->data, cap);
  xmalloc(newBuff);

  s->data = newBuff;
  s->cap = cap;
}

static void append(str* s, uint8_t* bufToAppend){
  uint32_t add = (uint32_t)strlen((char*)bufToAppend);
  reserve(s, s->size + add + 1);
  memcpy(s->data + s->size, bufToAppend, add);

  s->size += add;
  s->data[s->size] = '\0';
}

//************************
// return a slice view obv
//************************
static str_slice str_slice_view(const str* s, uint32_t start, uint32_t end) {
  if (!s || start > end || end > s->size) return (str_slice){0};
  return (str_slice){s->data + start, end - start };
}

// *********************************
// return an owned string from slice
// *********************************
static str str_from_slice(str_slice sl) {
  uint8_t* data = (uint8_t*)malloc(sl.len + 1);
  xmalloc(data);
  memcpy(data, sl.data, sl.len);
  data[sl.len] = '\0';
  return (str){ .data = data, .size = sl.len, .cap = sl.len + 1 };
}

static void free_str(str* s){
  if(!s) return;
  free(s->data);
  s->data = NULL;
  s->size = 0;
  s->cap = 0;
}

#endif
