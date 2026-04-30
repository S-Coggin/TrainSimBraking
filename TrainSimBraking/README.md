# TrainSim Braking Model

A simplified C++ console application that models train braking distance under different operating conditions.

This project was built as a focused learning exercise in C++ and Visual Studio to explore simulation-style thinking: defining inputs, calculating system behavior, comparing scenarios, and presenting results clearly.

## What It Does

The simulator calculates estimated braking behavior using:

- Train speed
- Train mass
- Braking force
- Friction coefficient
- Track grade

It outputs:

- Speed in meters per second
- Deceleration
- Stopping time
- Stopping distance
- Safety buffer
- Scenario comparison table
- Simple visual bar chart

## Example Console Output

```text
RAIL BRAKING DISTANCE SIMULATOR
================================

Scenario: Baseline

Inputs:
  Speed:               45 mph
  Mass:                180000 kg
  Brake Force:         220000 N
  Friction Coefficient:0.18
  Grade:               0%

Simulating braking physics under varying conditions...

Results:
------------------------------------------------
  Speed:               20.12 m/s
  Deceleration:        2.99 m/s^2
  Stopping Time:       6.73 seconds
  Stopping Distance:   67.72 meters
  Safety Buffer:       88.03 meters
------------------------------------------------

SCENARIO COMPARISON
============================================================
Scenario          Speed       Grade     Stop Dist    Visual
------------------------------------------------------------
Low Speed         25 mph      0%        20 m         ##
Medium Speed      35 mph      0%        40 m         ####
Baseline          45 mph      0%        67 m         ######
Uphill Grade      45 mph      2%        63 m         ######
Downhill Grade    45 mph      -2%       72 m         #######
High Speed        55 mph      -2%       108 m        ##########
============================================================

Note: This is a simplified learning model, not a production railway simulator.
Future improvement: run multiple scenarios concurrently using std::thread.