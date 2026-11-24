#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int n = atoi(argv[1]); // # of pages from user
    int page_size = getpagesize(); // sys page size in bytes

    char *mem = malloc((size_t)n * page_size); // allocate n pages
    printf("Allocated %d pages of %d bytes\n", n, page_size);

    free(mem);
    return 0;
}