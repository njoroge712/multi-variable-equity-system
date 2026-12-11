# Multi-Variable Equity Scoring System
An algorithmic framework implemented in C designed to evaluate community resource needs using multi-variable data points. Traditional systems often rely on rigid, single-metric evaluations (such as baseline income) to determine aid or infrastructure allocation. This project introduces a programmatic approach that balances intersecting socioeconomic variables to generate a dynamic Equity Score, ensuring resources are directed where they are needed most.

## Overview & Logic
The system utilizes a custom data structure to track key socioeconomic markers for any given community region. It then processes these markers through a weighted algorithm to output a score from 0.00 to 100.00.
Lower Scores: Indicate low equity, high vulnerability, and a high priority for resource allocation.
Higher Scores: Indicate resource stability.

## The Scoring Formula
The algorithm normalizes and balances three critical metrics:
- Average Income Level (40% Weight): Evaluates local financial capacity.
- Infrastructure Access Score (40% Weight): Evaluates current access to roads, water, power, and digital connectivity.
- Population Density Ratio (20% Weight): Assesses the strain on existing infrastructure; high population density coupled with low resources heavily penalizes the final equity score.

### Bounds and Status Bands
- Each part of the score is capped at its own weight: incomes of 10,000 or more earn the full 40 points, and density ratios of 1.0 or less earn the full 20.
- Inputs that can't be scored (negative income, infrastructure outside 1–10, or a density of 0 or less) are flagged as invalid; they are not given a score.
- The status comes from the score itself:
  - Below 40: Priority Allocation Required
  - 40 to 69.99: Monitor - Moderate Need
  - 70 and above: Resource Stable

## Technical Implementation
The project is built entirely in C to demonstrate efficient data structuring, memory optimization, and functional programming.

### Key Components:
Custom struct: A Community data structure encapsulates the data fields, keeping the data models clean, modular, and easy to scale.
Algorithmic Normalization: The calculate_equity_score function handles data normalization, ensuring different scales (e.g., income figures vs. a 1–10 infrastructure scale) map perfectly onto the final 100-point index.
Simulated Datasets: The main execution initializes distinct regional profiles—including developing agricultural sectors and established urban hubs—to prove the algorithm's real-world decision-making utility.

## How to Run Locally
Clone the repository:

Bash
git clone https://github.com/njoroge712/multi-variable-equity-system.git
cd multi-variable-equity-system
Compile the code:

Bash
gcc main.c -o equity_scorer
Execute the binary:

Bash
./equity_scorer
Repository Tag / About Section:
A data-driven C program using custom structures and weighted algorithms to model, normalize, and score regional socioeconomic equity for optimized resource allocation.
