// Implement memmove() standard C library function without using
// the standard C library. Must handle overlapping source/destination
// memory regions without data corruption.

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

void mem_move(void* dst, const void* src, size_t len) {
    if (len == 0) {
        return;
    }

    uint8_t* from = (uint8_t*)src;
    uint8_t* to = (uint8_t*)dst;

    // Handle the special overlap case
    if (((uintptr_t)dst > (uintptr_t)src) &&
        ((uintptr_t)dst < (uintptr_t)src + len)) {
        from = (uint8_t*)src + len - 1;
        to = (uint8_t*)dst + len - 1;

        for (size_t i = 0; i < len; i++) {
            *to-- = *from--;
        }
        return;
    }

    for (size_t i = 0; i < len; i++) {
        *to++ = *from++;
    }
}


void test(int to, int from, int len) {
    uint8_t data[10] = {0};

    for (int i = 0; i < 10; i++) {
        data[i] = i;
    }

    printf("From %i to %i; len = %i:\n", from, to, len);

    printf("Before: ");
    for (unsigned int i = 0; i < 10; i++) {
        printf("%u, ", data[i]);
    }

    mem_move(&data[to], &data[from], len);

    printf("\n" "After : ");
    for (unsigned int i = 0; i < 10; i++) {
        printf("%u, ", data[i]);
    }

    printf("\n\n");
}

void main() {
    // Case 1: Unsafe to copy all left to right
    // Src:  ***********
    // Dst:     ************
    // In this case, Dst is between (Src + 1) and (Src + len - 1)
    test(/* to */ 3, /* from */ 1, /* len */ 5);

    // Case 2: Safe to just copy all, left to right
    // Src:     ***********
    // Dst:  ************
    test(/* to */ 1, /* from */ 3, /* len */ 5);

    // Case 3: Safe to just copy all, left to right
    // Src:  ****
    // Dst:      ****
    test(/* to */ 5, /* from */ 1, /* len */ 3);

    // Case 4: Safe to just copy all, left to right
    // Src:      ****
    // Dst:  ****
    test(/* to */ 1, /* from */ 5, /* len */ 3);

    // Case 5: Unsafe corner case when dst starts at (src + len - 1)
    // Src:  ****
    // Dst:     ****
    test(/* to */ 5, /* from */ 1, /* len */ 5);
}
