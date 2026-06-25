#include <stdio.h>
#include <string.h>

// Define a structure to hold community data variables
struct Community {
    char name[50];
    float average_income;       // Scale: 0 to 10,000+
    float infrastructure_score; // Scale: 1 to 10 (1 = poor, 10 = excellent)
    float population_density;   // Scale: Low, Med, High (represented numerically)
};

// Function to calculate the Multi-Variable Equity Score
float calculate_equity_score(struct Community c) {
    // Normalize and weight the variables
    // Lower income and lower infrastructure increase the urgency (lower equity score)
    float income_weight = (c.average_income / 10000.0) * 40.0; 
    float infra_weight = (c.infrastructure_score / 10.0) * 40.0;
    float density_weight = (1.0 / c.population_density) * 20.0; // High density with low resources drops the score
    
    float total_score = income_weight + infra_weight + density_weight;
    
    // Cap the score at 100
    if (total_score > 100.0) total_score = 100.0;
    
    return total_score;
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
    printf("Status: Priority Allocation Required\n\n");

    printf("-------------------------------------------\n\n");

    printf("Community: %s\n", c2.name);
    printf("Calculated Equity Score: %.2f / 100.00\n", score2);
    printf("Status: Resource Stable\n");

    return 0;
}