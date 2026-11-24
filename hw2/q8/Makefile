all: mmap_faults

mmap_faults: mmap_faults.c
	gcc -Wall -o mmap_faults mmap_faults.c

run: mmap_faults
	/usr/bin/time -f "minor faults: %R, major faults: %F" ./mmap_faults 4096 1
	/usr/bin/time -f "minor faults: %R, major faults: %F" ./mmap_faults 8192 1
	/usr/bin/time -f "minor faults: %R, major faults: %F" ./mmap_faults 16384 1
	/usr/bin/time -f "minor faults: %R, major faults: %F" ./mmap_faults 4096 2
	/usr/bin/time -f "minor faults: %R, major faults: %F" ./mmap_faults 8192 2
	/usr/bin/time -f "minor faults: %R, major faults: %F" ./mmap_faults 16384 2

clean:
	rm -f mmap_faults