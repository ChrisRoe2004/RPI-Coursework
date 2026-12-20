# Distance Fields and Fast Marching

**Course:** CSCI 1200 – Data Structures  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2023  
**Language:** C++

## Overview

An image processing application that calculates
and visualizes distance fields using multiple
algorithms, including a priority queue-based
fast marching method.

## Features

- Naive Euclidean distance calculation
- Optimized black pixel distance calculation
- Priority queue-based fast marching
- Custom binary min-heap implementation
- Map-based heap indexing
- Dynamic priority updates
- Grayscale visualization
- Banded grayscale visualization
- Rainbow visualization
- PPM image processing

## Program Structure

- `main.cpp` – Distance field algorithms,
  image processing, and visualization.
- `priority_queue.h` – Custom priority queue
  implementation.
- `image.cpp` – Provided image loading and
  saving implementation.
- `image.h` – Provided templated image class
  and pixel representations.

## Supporting Files

- `tiny_5x5.ppm`
- `small_10x10.ppm`
- `squiggle_30x30.ppm`
- `lines_100x100.ppm`
- `data_structures_300x300.ppm`
- `dots_1000x1000.ppm`

The input images provide different shapes,
resolutions, and computational workloads.

## Concepts Demonstrated

- Priority queues
- Binary heaps
- Associative containers
- Heap percolation
- Spatial algorithms
- Euclidean distance
- Graph-based distance propagation
- Image processing
- Algorithmic optimization
- Computational complexity
- Data visualization

## Compilation

    g++ -std=c++11 -O2 main.cpp image.cpp -o HW10

## Usage

    ./HW10 input.ppm output.ppm method style

Available distance field methods:

- `naive_method`
- `improved_method`
- `pq_with_map`

Available visualization styles:

- `greyscale`
- `grey_bands`
- `rainbow`

Example:

    ./HW10 data_structures_300x300.ppm output.ppm pq_with_map rainbow
