#include <stdio.h>
#include <string.h>

// Scoring weights (must add up to 100)
#define INCOME_WEIGHT   40.0f
#define INFRA_WEIGHT    40.0f
#define DENSITY_WEIGHT  20.0f

// Normalization limits
#define INCOME_CEILING  10000.0f // Incomes at or above this earn the full income weight
#define INFRA_MAX       10.0f    // Infrastructure is scored 1 to 10
#define DENSITY_MIN     1.0f     // Ratios at or below 1.0 mean no strain (full density weight)

// Status bands
#define PRIORITY_BELOW  40.0f    // Scores under this need priority allocation
#define STABLE_FROM     70.0f    // Scores at or above this are resource stable

#define INVALID_SCORE   -1.0f

// Define a structure to hold community data variables
struct Community {
    char name[50];
    float average_income;       // Scale: 0 to 10,000+
    float infrastructure_score; // Scale: 1 to 10 (1 = poor, 10 = excellent)
    float population_density;   // Population-to-resource ratio, must be above 0 (higher = more strain)
};

// Keep a value within [low, high]
static float clampf(float value, float low, float high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

// Function to calculate the Multi-Variable Equity Score.
// Returns a score from 0.00 to 100.00, or INVALID_SCORE if the data cannot be scored.
float calculate_equity_score(struct Community c) {
    // Reject data that would break the formula (e.g. dividing by zero density)
    if (c.average_income < 0.0f ||
        c.infrastructure_score < 1.0f || c.infrastructure_score > INFRA_MAX ||
        c.population_density <= 0.0f) {
        return INVALID_SCORE;
    }

    // Normalize each variable to 0-1, then apply its weight.
    // Each part is capped so it can never exceed its own share of the score.
    float income_part = clampf(c.average_income / INCOME_CEILING, 0.0f, 1.0f) * INCOME_WEIGHT;
    float infra_part = (c.infrastructure_score / INFRA_MAX) * INFRA_WEIGHT;

    // Higher density means more strain, so the density part shrinks as the ratio grows
    float density = clampf(c.population_density, DENSITY_MIN, c.population_density);
    float density_part = (DENSITY_MIN / density) * DENSITY_WEIGHT;

    return clampf(income_part + infra_part + density_part, 0.0f, 100.0f);
}

// Derive the allocation status from the score
const char *equity_status(float score) {
    if (score < 0.0f) return "Invalid Data - Check Inputs";
    if (score < PRIORITY_BELOW) return "Priority Allocation Required";
    if (score < STABLE_FROM) return "Monitor - Moderate Need";
    return "Resource Stable";
}

int main() {
    // Initialize community profiles using the structure
    struct Community c1;
    strcpy(c1.name, "Kinangop Sector A");
    c1.average_income = 2500.0;       // Limited average income
    c1.infrastructure_score = 3.5;    // Developing infrastructure
    c1.population_density = 4.0;      // High density relative to resources

    struct Community c2;
    strcpy(c2.name, "Urban Hub Sector B");
    c2.average_income = 8500.0;       // Higher average income
    c2.infrastructure_score = 8.5;    // Advanced infrastructure
    c2.population_density = 2.0;      // Stable density per resource ratio

    // Calculate scores
    float score1 = calculate_equity_score(c1);
    float score2 = calculate_equity_score(c2);

    // Output the results
    printf("=== MULTI-VARIABLE EQUITY SCORING SYSTEM ===\n\n");
    printf("Community: %s\n", c1.name);
    printf("Calculated Equity Score: %.2f / 100.00\n", score1);
    printf("Status: %s\n\n", equity_status(score1));

    printf("-------------------------------------------\n\n");

    printf("Community: %s\n", c2.name);
    printf("Calculated Equity Score: %.2f / 100.00\n", score2);
    printf("Status: %s\n", equity_status(score2));

    return 0;
}
