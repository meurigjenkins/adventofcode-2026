#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// returns negative value if a should come before b
// returns zero if they're equal
// returns positive value if a should come after b
static int compare_int(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}


int main(void) {
    char line[4096];                    // Reserves 4096 bytes of memory to hold one line of text at a time
    int *nums = NULL;                   // int array initiated with no memory (yet)
    size_t count = 0, capacity = 0;
    long part1 = 0;

    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\n")] = '\0'; // Strips trailing newline

        // Parsing/Validation
        char *end; // Tracks where the int ends when we parse the line with strtol(), i.e. "123abc" ends before the character a
        errno = 0; // Resets errno so old strtol() errors are cleared
        long val = strtol(line, &end, 10);
        if (end == line             // no int found in line
            || *end != '\0'         // additional chars present after int
            || errno == ERANGE      // true when strtol() triggered a range error
            || val < INT_MIN        
            || val > INT_MAX) {
            fprintf(stderr, "SKIP - Invalid line: \"%s\"\n", line);
            continue;
        }

        // Array resizing
        if (count == capacity) {
            size_t new_c = capacity ? capacity * 2 : 16;
            int *tmp = realloc(nums, new_c * sizeof *nums);
            if (!tmp) {
                perror("realloc");
                free(nums);
                return EXIT_FAILURE;
            }
            nums = tmp;
            capacity = new_c;        
        }

        // Add value
        nums[count++] = (int)val;
    }

    // Sort array
    qsort(nums, count, sizeof *nums, compare_int);

    // Determine the 3 most common integers
    int c1 = 0, c2 = 0, c3 = 0;     // counts
    int v1 = 0, v2 = 0, v3 = 0;     // values

    size_t i = 0;
    while (i < count) {
        int value = nums[i];
        int run = 0;
        while (i < count && nums[i] == value) {
            run++;
            i++;
        }

        if (run > c1) {
            // current run becomes c1, c1 becomes c2, c2 becomes c3
            c3 = c2;    v3 = v2;
            c2 = c1;    v2 = v1;
            c1 = run;   v1 = value;
        } else if (run > c2) {
            // current run becomes c2, c2 becomes c3
            c3 = c2;    v3 = v2;
            c2 = run;   v2 = value;
        } else if (run > c3) {
            // current run becomes c3
            c3 = run;   v3 = value;
        }
    }
    printf("Most common: %d (%d occurences)\n", v1, c1);
    printf("Second most common: %d (%d occurences)\n", v2, c2);
    printf("Third most common: %d (%d occurences)\n", v3, c3);

    part1 = v1 * v2 * v3;
    free(nums);

    printf("Part 1: %ld\n", part1);
    return EXIT_SUCCESS;
}