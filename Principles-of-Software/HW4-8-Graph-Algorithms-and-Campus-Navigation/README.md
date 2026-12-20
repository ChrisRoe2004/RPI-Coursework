# Graph Algorithms and RPI Campus Navigation

**Course:** CSCI 2600 – Principles of Software  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2024  
**Language:** Java

## Overview

A graph-based software project developed across Homeworks 4–8. It implements a generic directed graph, explores relationships between professors and LEGO parts, and applies shortest-path algorithms to an interactive navigation map of the RPI campus.

## Concepts Demonstrated

- Generic abstract data types and directed graphs
- Breadth-first search and Dijkstra's shortest-path algorithm
- Weighted edges and CSV data processing
- Model-view-controller architecture and JavaFX
- Unit testing and route validation with JUnit

## Running the Application

Requires JDK 21 and Maven.

From this directory, launch the interactive campus map:

```sh
mvn javafx:run
```

Select a starting building and destination by clicking their markers. The shortest path is displayed on the map, with zoom, panning, and reset controls.

To run the command-line campus navigator:

```sh
mvn compile
java -cp target/classes hw7.CampusPaths
```

Enter `m` to view the available commands.

## Testing

```sh
mvn test
```

Tests cover graph operations, professor connections, weighted LEGO paths, campus directions, and shortest-distance validation.
