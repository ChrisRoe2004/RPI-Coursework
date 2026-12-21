# Graph Algorithms and RPI Campus Navigation

**Course:** CSCI 2600 – Principles of Software  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2024  
**Language:** Java

## Overview

A graph-based software project developed across Homeworks
4–8. The project implements a generic directed graph,
analyzes relationships between professors and LEGO parts,
and applies shortest-path algorithms to campus navigation
at Rensselaer Polytechnic Institute.

## Features

- Generic directed graphs with labeled and weighted edges
- Professor connections based on shared courses
- Breadth-first search for professor paths
- Weighted paths between LEGO parts
- Dijkstra's shortest-path algorithm
- Campus building lookup and walking directions
- Interactive JavaFX campus map with route visualization
- Map zoom, panning, and reset controls
- Unit testing and shortest-path validation

## Program Structure

- `src/main/java/hw4/` – Generic graph, edge, and graph wrapper classes.
- `src/main/java/hw5/` – Professor data parsing and pathfinding.
- `src/main/java/hw6/` – LEGO data parsing and weighted pathfinding.
- `src/main/java/hw7/` – Campus data parsing, routing, and command-line interface.
- `src/main/java/hw8/RPICampusPathsMain.java` – JavaFX navigation interface.
- `src/test/java/` – Graph, pathfinding, and campus routing tests.
- `data/` – Course-provided datasets and campus map.
- `pom.xml` – Maven build and dependency configuration.

The original campus navigator includes acknowledgments
to Chris Roe and Kuzmin.

## Concepts Demonstrated

- Generic abstract data types
- Directed and weighted graphs
- Breadth-first search
- Dijkstra's shortest-path algorithm
- Priority queues
- Graph traversal
- CSV data parsing
- Graphical user interfaces
- Event-driven programming
- Unit and regression testing

## Compilation

Requires Java 21 and Apache Maven.

    mvn compile

## Usage

To launch the interactive campus map:

    mvn javafx:run

Select a starting building and destination by clicking
their markers. The application displays the calculated
route.

To launch the command-line campus navigator:

    java -cp target/classes hw7.CampusPaths

Enter `b` to list buildings, `r` to calculate a route,
`m` to view the command menu, or `q` to quit.

To run the automated tests:

    mvn test
