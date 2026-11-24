#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h> // added for memset

int main(int argc, char *argv[]) {
    int n = atoi(argv[1]); 
    int page_size = getpagesize();

    char *mem = malloc((size_t)n * page_size);
    memset(mem, 0, (size_t)n * page_size); // initialize, writing to every byte
    printf("Allocated %d pages of %d bytes\n", n, page_size);

    free(mem);
    return 0;
}