# Markov Weather Simulation

## Overview

This project implements a weather simulation using **Markov Chains**, modeling daily weather transitions over time. It demonstrates probabilistic state transitions, statistical analysis, and convergence behavior.

---

## Theory: Markov Chains

A **Markov Chain** is a stochastic process in which the next state depends only on the current state.

### Markov Property

P(Xₙ₊₁ | Xₙ, Xₙ₋₁, ..., X₀) = P(Xₙ₊₁ | Xₙ)

This means the future is independent of the past given the present.

---

## State Space

The system uses three weather states:

- Sunny
- Cloudy
- Rainy

---

## Transition Matrix

The probabilities of transitioning between states are defined as:

| From / To | Sunny | Cloudy | Rainy |
|----------|------|--------|-------|
| Sunny    | 0.7  | 0.2    | 0.1   |
| Cloudy   | 0.3  | 0.4    | 0.3   |
| Rainy    | 0.2  | 0.3    | 0.5   |

---

## Simulation Process

1. Start from an initial state (Sunny)
2. Generate a random number in [0,1]
3. Choose the next state based on transition probabilities
4. Repeat for 365 days (1 year)

---

## Features

- Weather simulation over time
- Statistical analysis (percentages)
- ASCII visualization
- CSV export for external graphing
- Convergence observation

---

## Results Interpretation

- Distribution of weather types (Sunny, Cloudy, Rainy)
- Longest streaks (e.g. consecutive rainy days)
- Climate classification (dry, moderate, rainy)

Running simulations over many years demonstrates convergence toward a **stationary distribution**.

---

## How to Run

```bash
gcc main.c -o weather
./weather