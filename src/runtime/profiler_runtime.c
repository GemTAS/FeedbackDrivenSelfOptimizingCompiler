#include "profiler_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LABELS 1000

typedef struct {
    char label[64];
    long long count;
} ProfileEntry;

ProfileEntry profile_table[MAX_LABELS];
int profile_count = 0;

void prof_hit(const char* label) {
    for (int i = 0; i < profile_count; i++) {
        if (strcmp(profile_table[i].label, label) == 0) {
            profile_table[i].count++;
            return;
        }
    }
    if (profile_count < MAX_LABELS) {
        strncpy(profile_table[profile_count].label, label, 63);
        profile_table[profile_count].count = 1;
        profile_count++;
    }
}

void prof_dump() {
    FILE* f = fopen("profile.txt", "w");
    if (!f) return;
    for (int i = 0; i < profile_count; i++) {
        fprintf(f, "%s: %lld\n", profile_table[i].label, profile_table[i].count);
    }
    fclose(f);
}

// Register dump hook on exit automatically when loaded
void __attribute__((constructor)) prof_init() {
    atexit(prof_dump);
}
