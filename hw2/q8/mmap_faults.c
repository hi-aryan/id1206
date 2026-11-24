#include <stdio.h> // for printf
#include <malloc.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <time.h>

int main(int argc, char** argv){

  clock_t start, end; // clock() instead of time()

  int num_pages = atoi(argv[1]);
  int option = atoi(argv[2]); // 1 = normal pages, 2 = huge pages
  int page_size = getpagesize ();

  printf("Allocating %d pages of %d bytes \n", num_pages, page_size);

  char *addr;

  start = clock(); // timer start

  int flags = MAP_PRIVATE | MAP_ANONYMOUS; // option 1, anonymous memory
  if (option == 2)
    flags |= MAP_HUGETLB; // option 2, use huge pages
  addr = (char*) mmap(NULL, num_pages * page_size, PROT_READ | PROT_WRITE, flags, -1, 0); // added

  if (addr == MAP_FAILED) {
    perror("mmap");
    exit(1);
  }

  //code below updates the pages
  char c = 'a';
  for(int i=0; i<num_pages; i++){
    addr[i*page_size] = c;
    c ++;
  }

  end = clock();// timer end

  printf("Elapsed time: %ld clock ticks (%f s)\n", // print elapsed time
         (long)(end - start), (double)(end - start) / CLOCKS_PER_SEC);

  for(int i=0; (i<num_pages && i<16); i++){
    printf("%c ", addr[i*page_size]);
  }
  printf("\n");

  munmap(addr, page_size*num_pages);

}