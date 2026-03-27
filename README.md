# 📅 Employee Shift Scheduling: Brute Force vs. Branch & Bound

![Language](https://img.shields.io/badge/Language-C++-blue.svg)
![Algorithm](https://img.shields.io/badge/Algorithm-Backtracking-red.svg)

## 📌 Overview
This repository contains two different algorithmic approaches to solve a complex Employee Scheduling Problem (Constraint Satisfaction Problem) using C++. The goal is to generate a valid 7-day shift schedule for 8 employees based on strict workload and availability constraints.

## ⚙️ The Problem Constraints
* **Workforce**: 8 Employees.
* **Daily Requirement**: Exactly 4 employees needed per day.
* **Workload Balance**: Exactly 4 employees must work 3 shifts/week, and the other 4 must work 4 shifts/week.
* **Availability**: Based on a predefined availability matrix.

## 🛠️ Approaches Included

### 1. Brute Force Approach (`/BruteForce_Approach`)
* **How it works**: Generates all possible valid daily combinations for the entire 7 days, and only checks the global workload constraints (3 shifts vs 4 shifts) at the very end.
* **Pros**: Simple to implement and understand.
* **Cons**: Massive search space. Highly inefficient and prone to long execution times due to evaluating millions of invalid paths.

### 2. Optimized: Branch and Bound (`/Optimized_BranchAndBound`)
* **How it works**: Uses Backtracking combined with an early-stopping mechanism (`lichConSoCaHopLe`). 
* **Optimization**: Before assigning a shift, it calculates the remaining capacity. If the current path can no longer mathematically satisfy the global workload constraint (e.g., too many shifts already assigned to one person), it immediately prunes that branch and backtracks.
* **Pros**: Drastically reduces the search space and execution time. 

## 🚀 How to Run
Navigate to the respective folder and compile using g++:
