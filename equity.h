#ifndef EQUITY_H
#define EQUITY_H

#include <stddef.h>

// Scoring weights (must add up to 100)
#define INCOME_WEIGHT   40.0f
#define INFRA_WEIGHT    40.0f
#define DENSITY_WEIGHT  20.0f

// Normalization limits
#define INCOME_CEILING  10000.0f // Incomes at or above this earn the full income weight
#define INFRA_MIN       1.0f     // Infrastructure is scored 1 to 10
#define INFRA_MAX       10.0f
#define DENSITY_MIN     1.0f     // Ratios at or below 1.0 mean no strain (full density weight)

// Status bands
#define PRIORITY_BELOW  40.0f    // Scores under this need priority allocation
#define STABLE_FROM     70.0f    // Scores at or above this are resource stable

#define INVALID_SCORE   -1.0f

#define NAME_LEN        50
#define MAX_COMMUNITIES 100

// Socioeconomic data for one community region
struct Community {
    char name[NAME_LEN];
    float average_income;       // 0 and up; values above INCOME_CEILING count as the ceiling
    float infrastructure_score; // 1 to 10 (1 = poor, 10 = excellent)
    float population_density;   // Population-to-resource ratio, above 0 (higher = more strain)
};

// Returns a score from 0.00 to 100.00, or INVALID_SCORE if the data cannot be scored.
float calculate_equity_score(const struct Community *c);

// Returns the allocation status for a score.
const char *equity_status(float score);

// Loads communities from a CSV file with the columns:
//   name,average_income,infrastructure_score,population_density
// A header row, blank lines and lines starting with '#' are skipped.
// Malformed lines are reported on stderr and skipped.
// Returns the number of communities loaded, or -1 if the file cannot be opened.
int load_communities(const char *path, struct Community *out, size_t max);

#endif
