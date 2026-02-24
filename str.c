#include "str.h"
#include <stdio.h>

int main(void){

  str idk = str_lit((uint8_t*)"hello");

  append(&idk, (uint8_t*)" world");
  printf("data: %s, size: %u, cap: %u\n", idk.data, idk.size, idk.cap);

  // non-owning slice view
  str_slice sl = str_slice_view(&idk, 3, 9);
  printf("data: %.*s, size:%u\n", sl.len, (const char*)sl.data, sl.len);

  // now you own the slice view 
  str hm = str_from_slice(sl);
  printf("data: %s, size: %u, cap: %u\n", hm.data, hm.size, hm.cap);
  free_str(&idk);
  free_str(&hm);
  return 0;
}
