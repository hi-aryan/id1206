all: allocator allocator_init

allocator: allocator.c
	gcc -Wall -o allocator allocator.c

allocator_init: allocator_init.c
	gcc -Wall -o allocator_init allocator_init.c

run: all
	/usr/bin/time --verbose ./allocator 1024
	/usr/bin/time --verbose ./allocator_init 1024

clean:
	rm -f allocator allocator_init