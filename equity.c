#include "equity.h"

#include <stdio.h>
#include <string.h>

// Keep a value within [low, high]
static float clampf(float value, float low, float high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

float calculate_equity_score(const struct Community *c) {
    // Reject data that would break the formula (e.g. dividing by zero density)
    if (c->average_income < 0.0f ||
        c->infrastructure_score < INFRA_MIN || c->infrastructure_score > INFRA_MAX ||
        c->population_density <= 0.0f) {
        return INVALID_SCORE;
    }

    // Normalize each variable to 0-1, then apply its weight.
    // Each part is capped so it can never exceed its own share of the score.
    float income_part = clampf(c->average_income / INCOME_CEILING, 0.0f, 1.0f) * INCOME_WEIGHT;
    float infra_part = (c->infrastructure_score / INFRA_MAX) * INFRA_WEIGHT;

    // Higher density means more strain, so the density part shrinks as the ratio grows
    float density = c->population_density < DENSITY_MIN ? DENSITY_MIN : c->population_density;
    float density_part = (DENSITY_MIN / density) * DENSITY_WEIGHT;

    return clampf(income_part + infra_part + density_part, 0.0f, 100.0f);
}

const char *equity_status(float score) {
    if (score < 0.0f) return "Invalid Data - Check Inputs";
    if (score < PRIORITY_BELOW) return "Priority Allocation Required";
    if (score < STABLE_FROM) return "Monitor - Moderate Need";
    return "Resource Stable";
}

int load_communities(const char *path, struct Community *out, size_t max) {
    FILE *file = fopen(path, "r");
    if (file == NULL) return -1;

    char line[256];
    size_t count = 0;
    int line_no = 0;

    while (fgets(line, sizeof line, file) != NULL) {
        line_no++;
        line[strcspn(line, "\r\n")] = '\0';

        // Skip blank lines, comments and the header row
        if (line[0] == '\0' || line[0] == '#') continue;
        if (line_no == 1 && strncmp(line, "name,", 5) == 0) continue;

        if (count == max) {
            fprintf(stderr, "%s:%d: limit of %zu communities reached, ignoring the rest\n",
                    path, line_no, max);
            break;
        }

        struct Community c;
        int consumed = 0;
        int fields = sscanf(line, "%49[^,],%f,%f,%f%n", c.name, &c.average_income,
                            &c.infrastructure_score, &c.population_density, &consumed);
        if (fields != 4 || line[consumed] != '\0') {
            fprintf(stderr, "%s:%d: skipping malformed line (expected name,income,infrastructure,density; "
                            "names can be at most %d characters)\n", path, line_no, NAME_LEN - 1);
            continue;
        }

        out[count++] = c;
    }

    fclose(file);
    return (int)count;
}
