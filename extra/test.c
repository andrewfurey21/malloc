// #include <sys/mman.h>
// #include <stdio.h>

// #include <unistd.h>

#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {

  int fd = open("./test.c", O_RDONLY);
  if (fd == -1) {
    printf("error");
    return 0;
  }

  char * x = mmap(0, 100, PROT_READ, MAP_PRIVATE, fd, 0);

  for (int i = 0; i < 100; i++) {
    printf("%c", x[i]);
  }

  // mprotect(x, 4096, PROT_READ | PROT_WRITE);
  // x[1024] = 1;
  // printf("%d\n", x[1024]);

  return 0;
}
