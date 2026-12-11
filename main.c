#include "equity.h"

#include <stdio.h>
#include <stdlib.h>

#define DEFAULT_DATA_FILE "data/regions.csv"

struct Result {
    const struct Community *community;
    float score;
};

// Lowest score first, so the highest-priority regions are listed at the top.
// Invalid entries (negative scores) sort to the end.
static int compare_results(const void *a, const void *b) {
    float sa = ((const struct Result *)a)->score;
    float sb = ((const struct Result *)b)->score;
    if (sa < 0.0f && sb >= 0.0f) return 1;
    if (sb < 0.0f && sa >= 0.0f) return -1;
    return (sa > sb) - (sa < sb);
}

int main(int argc, char *argv[]) {
    const char *path = argc > 1 ? argv[1] : DEFAULT_DATA_FILE;

    struct Community communities[MAX_COMMUNITIES];
    int count = load_communities(path, communities, MAX_COMMUNITIES);
    if (count < 0) {
        fprintf(stderr, "Could not open data file: %s\n", path);
        return EXIT_FAILURE;
    }
    if (count == 0) {
        fprintf(stderr, "No communities found in %s\n", path);
        return EXIT_FAILURE;
    }

    struct Result results[MAX_COMMUNITIES];
    for (int i = 0; i < count; i++) {
        results[i].community = &communities[i];
        results[i].score = calculate_equity_score(&communities[i]);
    }
    qsort(results, (size_t)count, sizeof results[0], compare_results);

    printf("=== MULTI-VARIABLE EQUITY SCORING SYSTEM ===\n");
    printf("Regions ranked by priority (lowest equity score first)\n\n");

    for (int i = 0; i < count; i++) {
        if (i > 0) printf("-------------------------------------------\n\n");
        printf("%d. Community: %s\n", i + 1, results[i].community->name);
        if (results[i].score < 0.0f) {
            printf("Calculated Equity Score: n/a\n");
        } else {
            printf("Calculated Equity Score: %.2f / 100.00\n", results[i].score);
        }
        printf("Status: %s\n\n", equity_status(results[i].score));
    }

    return EXIT_SUCCESS;
}
