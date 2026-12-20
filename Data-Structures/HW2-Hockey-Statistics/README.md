# Hockey Statistics Analysis

**Course:** CSCI 1200 – Data Structures  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2023  
**Language:** C++

## Overview

A command-line sports analytics program that processes
historical college hockey game records to generate
team rankings, player statistics, and custom
statistical reports.

## Features

- Parsing historical hockey game records
- Team performance and winning percentage calculations
- Player goal, assist, and penalty tracking
- Multi-criteria team and player rankings
- Custom penalty-to-name-length analysis
- Dynamically formatted statistical reports

## Program Structure

- `HW2.cpp` – Main program, data parsing, and reporting.
- `team.cpp` / `team.h` – Team statistics and rankings.
- `player.cpp` / `player.h` – Player statistics and rankings.
- `penal.cpp` / `penal.h` – Custom penalty-to-name-length
  statistics.

## Supporting Files

- `2011_all.txt` – 2011 hockey game records.
- `2012_all.txt` – 2012 hockey game records.
- `2012_ecac.txt` – ECAC hockey game records.
- `2012_small.txt` – Smaller testing dataset.
- `no_penalties_or_overtime.txt` – Edge-case dataset.
- `testText.txt` – Custom testing dataset.

## Concepts Demonstrated

- Object-oriented programming
- Classes and encapsulation
- Multi-file C++ architecture
- Standard Template Library (STL)
- Vectors and data manipulation
- Custom sorting comparators
- File parsing and statistical analysis
- Formatted file output

## Compilation

    g++ -std=c++11 HW2.cpp team.cpp player.cpp penal.cpp -o HW2

## Usage

    ./HW2 input.txt output.txt mode

Available modes:

- `--team_stats`
- `--player_stats`
- `--custom_stats`

Example:

    ./HW2 2012_all.txt output.txt --team_stats
