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
    long part2 = 0;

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

    // 3 most common integers
    int gc1 = 0, gc2 = 0, gc3 = 0;
    int gv1 = 0, gv2 = 0, gv3 = 0;

    // 3 least common integers
    int lc1 = INT_MAX, lc2 = INT_MAX, lc3 = INT_MAX;
    int lv1 = 0, lv2 = 0, lv3 = 0;

    size_t i = 0;
    while (i < count) {
        int value = nums[i];
        int run = 0;
        while (i < count && nums[i] == value) {
            run++;
            i++;
        }
        
        // Determine 3 most common
        if (run > gc1) {
            gc3 = gc2; gv3 = gv2;
            gc2 = gc1; gv2 = gv1;
            gc1 = run; gv1 = value;
        } else if (run > gc2) {
            gc3 = gc2; gv3 = gv2;
            gc2 = run; gv2 = value;
        } else if (run > gc3) {
            gc3 = run; gv3 = value;
        }

        // Determine 3 least common
        if (run < lc1) {
            lc3 = lc2; lv3 = lv2;
            lc2 = lc1; lv2 = lv1;
            lc1 = run; lv1 = value;
        } else if (run < lc2) {
            lc3 = lc2; lv3 = lv2;
            lc2 = run; lv2 = value;
        } else if (run < lc3) {
            lc3 = run; lv3 = value;
        }
    }
    printf("Most common: %d (%d occurences)\n", gv1, gc1);
    printf("Second most common: %d (%d occurences)\n", gv2, gc2);
    printf("Third most common: %d (%d occurences)\n", gv3, gc3);

    printf("Least common: %d (%d occurences)\n", lv1, lc1);
    printf("Second least common: %d (%d occurences)\n", lv2, lc2);
    printf("Third least common: %d (%d occurences)\n", lv3, lc3);

    part1 = gv1 * gv2 * gv3;
    part2 = lv1 * lv2 * lv3;
    free(nums);

    printf("Part 1: %ld\n", part1);
    printf("Part 2: %ld\n", part2);
    return EXIT_SUCCESS;
}