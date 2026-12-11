# Multi-Variable Equity Scoring System
An algorithmic framework implemented in C designed to evaluate community resource needs using multi-variable data points. Traditional systems often rely on rigid, single-metric evaluations (such as baseline income) to determine aid or infrastructure allocation. This project introduces a programmatic approach that balances intersecting socioeconomic variables to generate a dynamic Equity Score, ensuring resources are directed where they are needed most.

## Overview & Logic
The system uses a custom data structure to track key socioeconomic markers for each community region, read from a CSV file. It then processes these markers through a weighted algorithm to output a score from 0.00 to 100.00, and ranks the regions so the highest-priority ones are listed first.

- **Lower scores** indicate low equity, high vulnerability, and a high priority for resource allocation.
- **Higher scores** indicate resource stability.

## The Scoring Formula
The algorithm normalizes and balances three critical metrics:

| Metric | Weight | Input range | Points |
|---|---|---|---|
| Average Income Level | 40% | 0 and up | `min(income / 10000, 1) × 40` |
| Infrastructure Access Score | 40% | 1 to 10 | `(infrastructure / 10) × 40` |
| Population Density Ratio | 20% | above 0 | `(1 / max(density, 1)) × 20` |

- **Average Income Level** evaluates local financial capacity.
- **Infrastructure Access Score** evaluates current access to roads, water, power, and digital connectivity.
- **Population Density Ratio** is the population relative to available resources, and assesses the strain on existing infrastructure. The higher the ratio, the fewer points a region earns. The density part is scored on its own; the strain from low infrastructure is captured by the infrastructure part.

### Worked example
Kinangop Sector A has an average income of 2,500, an infrastructure score of 3.5 and a density ratio of 4.0:

```
income:         (2500 / 10000) × 40 = 10.00
infrastructure: (3.5 / 10)     × 40 = 14.00
density:        (1 / 4.0)      × 20 =  5.00
                                      -----
equity score                          29.00  → Priority Allocation Required
```

### Bounds and Status Bands
- Each part of the score is capped at its own weight: incomes of 10,000 or more earn the full 40 points, and density ratios of 1.0 or less earn the full 20.
- Inputs that can't be scored (negative income, infrastructure outside 1–10, or a density of 0 or less) are flagged as invalid; they are not given a score.
- The status comes from the score itself:
  - Below 40: Priority Allocation Required
  - 40 to 69.99: Monitor - Moderate Need
  - 70 and above: Resource Stable

All weights, limits and status thresholds are named constants in `equity.h`, so they can be tuned in one place.

## Technical Implementation
The project is built entirely in C to demonstrate efficient data structuring and modular design.

### Key Components
- **Custom struct:** A `Community` data structure encapsulates the data fields, keeping the data model clean, modular, and easy to scale.
- **Algorithmic normalization:** `calculate_equity_score` normalizes each variable so different scales (e.g., income figures vs. a 1–10 infrastructure scale) map onto the final 100-point index, with each part held to its own weight.
- **CSV input:** `load_communities` reads regional profiles from a CSV file, skipping and reporting malformed lines.
- **Priority ranking:** Regions are sorted by score so those most in need appear first.

### Project Layout
```
equity.h               Community struct, constants and function declarations
equity.c               Scoring, status bands and CSV loading
main.c                 Loads the data, ranks regions and prints the report
data/regions.csv       Sample regional profiles
tests/test_equity.c    Unit tests
Makefile               Build, run and test targets
```

## How to Run Locally
Clone the repository:

```bash
git clone https://github.com/njoroge712/multi-variable-equity-system.git
cd multi-variable-equity-system
```

Compile and run with the sample data:

```bash
make
./equity_scorer
```

Or score your own data file:

```bash
./equity_scorer path/to/regions.csv
```

Run the tests:

```bash
make test
```

Without `make`, you can compile directly with `gcc main.c equity.c -o equity_scorer`.

### Data Format
The CSV file needs a header row and one region per line. Names can be up to 49 characters and cannot contain commas. Lines starting with `#` are treated as comments.

```
name,average_income,infrastructure_score,population_density
Kinangop Sector A,2500,3.5,4.0
Urban Hub Sector B,8500,8.5,2.0
```

### Sample Output
```
=== MULTI-VARIABLE EQUITY SCORING SYSTEM ===
Regions ranked by priority (lowest equity score first)

1. Community: Kinangop Sector A
Calculated Equity Score: 29.00 / 100.00
Status: Priority Allocation Required

-------------------------------------------

2. Community: Urban Hub Sector B
Calculated Equity Score: 78.00 / 100.00
Status: Resource Stable
```

## License
This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.
