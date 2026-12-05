#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char letters[] = "roygbv";
#define NUM_COLOURS 6

static int determine_offset(int start, int end) {
    int result = (int)end - (int)start;
    if (result < 1) {
        result += NUM_COLOURS;
    }
    return result;
}

void sort_by_priority(char *s) {
    // Priority order, highest first
    const char order[] = "rvbgyo";
    int counts[256] = {0};

    // Count each char
    for (char *p = s; *p; p++) {
        counts[(unsigned char)*p]++;
    }

    // Write chars back in priority order
    char *out = s;
    for (const char *o = order; *o; o++) {
        for (int i = 0; i < counts[(unsigned char)*o]; i++) {
            *out++ = *o;
        }
    }
    *out = '\0';
}

int main(void) {
    char line[4096];

    if (fgets(line, sizeof line, stdin) == NULL) {
        fprintf(stderr, "Error: no input\n");
        return 1;
    }

    // Strip trailing \n and \r
    size_t len = strcspn(line, "\r\n");
    int had_newline = (line[len] != '\0');
    line[len] = '\0';

    // Line length check
    if (!had_newline && len == sizeof line - 1) {
        int ch = fgetc(stdin);
        if (ch != EOF) {
            fprintf(stderr, "Error: line too long\n");
            return 1;
        }
    }

    int result = 0;
    int current = 0; // r

    // Sort by priority before iteration
    sort_by_priority(line);

    // Iterate by char
    for (size_t i = 0; line[i] != '\0'; i++) {
        const char *p = strchr(letters, line[i]); // Pointer indicates position in roygbv (i.e. r=0,o=2,y=3)
        if (p == NULL) {
            fprintf(stderr, "Error: invalid char '%c' at position %zu\n", line[i], i);
            return 1;
        }        
        int next = (int)(p - letters);
        result += determine_offset(current, next);
        current = next;
    }

    printf("result: %d\n", result);
    return EXIT_SUCCESS;
}