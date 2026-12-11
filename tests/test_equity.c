#include "equity.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

static int failures = 0;
static int checks = 0;

#define CHECK(cond, msg) do { \
    checks++; \
    if (!(cond)) { failures++; printf("FAIL: %s (line %d)\n", msg, __LINE__); } \
} while (0)

#define CHECK_SCORE(actual, expected, msg) \
    CHECK(fabsf((actual) - (expected)) < 0.01f, msg)

static float score_of(float income, float infra, float density) {
    struct Community c = { "test", income, infra, density };
    return calculate_equity_score(&c);
}

static void test_sample_regions(void) {
    CHECK_SCORE(score_of(2500, 3.5f, 4.0f), 29.0f, "Kinangop sample scores 29");
    CHECK_SCORE(score_of(8500, 8.5f, 2.0f), 78.0f, "Urban Hub sample scores 78");
}

static void test_component_caps(void) {
    // Density at or below 1.0 earns exactly the full 20 points, never more
    CHECK_SCORE(score_of(2500, 3.5f, 0.5f), 44.0f, "density below 1 is capped at 20 points");
    CHECK_SCORE(score_of(2500, 3.5f, 1.0f), 44.0f, "density of 1 earns 20 points");
    // Income above the ceiling earns exactly the full 40 points, never more
    CHECK_SCORE(score_of(20000, 1.0f, 4.0f), 49.0f, "income above ceiling is capped at 40 points");
    CHECK_SCORE(score_of(1e6f, 10.0f, 0.1f), 100.0f, "best possible inputs score 100");
    CHECK_SCORE(score_of(0, 1.0f, 1000.0f), 4.02f, "worst valid inputs score near 0");
}

static void test_invalid_inputs(void) {
    CHECK(score_of(2500, 3.5f, 0.0f) == INVALID_SCORE, "density of 0 is invalid");
    CHECK(score_of(2500, 3.5f, -2.0f) == INVALID_SCORE, "negative density is invalid");
    CHECK(score_of(-5, 5.0f, 2.0f) == INVALID_SCORE, "negative income is invalid");
    CHECK(score_of(5000, 0.5f, 2.0f) == INVALID_SCORE, "infrastructure below 1 is invalid");
    CHECK(score_of(5000, 11.0f, 2.0f) == INVALID_SCORE, "infrastructure above 10 is invalid");
}

static void test_status_bands(void) {
    CHECK(strcmp(equity_status(INVALID_SCORE), "Invalid Data - Check Inputs") == 0, "invalid status");
    CHECK(strcmp(equity_status(0.0f), "Priority Allocation Required") == 0, "0 is priority");
    CHECK(strcmp(equity_status(39.99f), "Priority Allocation Required") == 0, "39.99 is priority");
    CHECK(strcmp(equity_status(40.0f), "Monitor - Moderate Need") == 0, "40 is monitor");
    CHECK(strcmp(equity_status(69.99f), "Monitor - Moderate Need") == 0, "69.99 is monitor");
    CHECK(strcmp(equity_status(70.0f), "Resource Stable") == 0, "70 is stable");
    CHECK(strcmp(equity_status(100.0f), "Resource Stable") == 0, "100 is stable");
}

static void test_csv_loading(void) {
    const char *path = "test_input.csv";
    FILE *f = fopen(path, "w");
    CHECK(f != NULL, "can create temporary CSV");
    if (f == NULL) return;
    fputs("name,average_income,infrastructure_score,population_density\r\n"
          "# a comment line\n"
          "Region One,2500,3.5,4.0\n"
          "\n"
          "Region Two,8500,8.5,2.0\r\n"
          "Broken Line,abc,1,1\n"
          "Too Few Fields,100,2\n"
          "Region Three,100,2,1.5\n", f);
    fclose(f);

    struct Community out[MAX_COMMUNITIES];
    int n = load_communities(path, out, MAX_COMMUNITIES);
    CHECK(n == 3, "loads 3 valid rows and skips header, comment, blank and malformed lines");
    if (n == 3) {
        CHECK(strcmp(out[0].name, "Region One") == 0, "first name read correctly");
        CHECK(strcmp(out[1].name, "Region Two") == 0, "Windows line endings handled");
        CHECK_SCORE(out[1].average_income, 8500.0f, "income read correctly");
        CHECK_SCORE(out[2].population_density, 1.5f, "density read correctly");
    }

    struct Community small[2];
    CHECK(load_communities(path, small, 2) == 2, "stops at the maximum count");

    remove(path);
    CHECK(load_communities("does_not_exist.csv", out, MAX_COMMUNITIES) == -1, "missing file returns -1");
}

int main(void) {
    test_sample_regions();
    test_component_caps();
    test_invalid_inputs();
    test_status_bands();
    test_csv_loading();

    printf("%d/%d checks passed\n", checks - failures, checks);
    return failures == 0 ? 0 : 1;
}
