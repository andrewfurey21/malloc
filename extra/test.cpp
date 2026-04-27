// #include <sys/mman.h>
// #include <stdio.h>

// #include <unistd.h>

#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

struct a {};

int main() {
  printf("%ld\n", sizeof(struct a));


  return 0;
}
