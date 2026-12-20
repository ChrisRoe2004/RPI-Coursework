# HW8 - Object-Oriented Ecosystem Simulation

**Course:** CSCI 1100 - Computer Science I  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Fall 2022  
**Language:** Python

## Overview

An object-oriented ecosystem simulation modeling the
interactions between bears, tourists, and berry populations
within a two-dimensional environment.

The simulation incorporates resource growth, directional
movement, resource consumption, proximity detection,
and dynamic population management.

## Programs

- `hw8_part1.py` - Initializes and displays the ecosystem
  from a JSON configuration file.
- `hw8_part2.py` - Executes a five-turn simulation of
  ecosystem interactions.
- `hw8_part3.py` - Implements an extended simulation
  with reserve populations, conditional entity entry,
  periodic reporting, and termination conditions.

## Classes

- `Bear.py` - Models bear movement, berry consumption,
  tourist encounters, and sleep cycles.
- `BerryField.py` - Manages the environmental grid,
  berry growth, propagation, and visualization.
- `Tourist.py` - Models tourist behavior, bear detection,
  and departure conditions.

## Supporting Files

- `bears_and_berries_1.json` - 10x10 ecosystem configuration.
- `bears_and_berries_2.json` - 20x20 ecosystem configuration.

## Concepts Demonstrated

- Object-oriented programming
- Classes and objects
- Modular program architecture
- Multi-agent simulation
- State management
- Grid traversal
- Euclidean distance calculations
- Dynamic population management
- JSON parsing
- Resource modeling
