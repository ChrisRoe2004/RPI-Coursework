# UDP Wordle Server

**Course:** CSCI 4210 – Operating Systems  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2025  
**Language:** C

## Overview

A networked word-guessing game that implements a
client-server architecture using UDP sockets.
The server manages independent game sessions,
validates guesses, evaluates character positions,
and tracks game statistics.

## Features

- UDP client-server communication
- Independent game sessions
- Unique game token assignment
- Dictionary-based word validation
- Seeded random word selection
- Character position and matching evaluation
- Guess limit enforcement
- Win and loss tracking
- Signal-controlled server shutdown

## Program Structure

- `hw4.c` – Server implementation, game management,
  guess evaluation, and UDP communication.
- `hw4-main.c` – Course-provided entry point and
  game statistics initialization.
- `hw4-client.c` – Command-line UDP game client.
- `knuth.txt` – Dictionary containing 5,757
  five-letter words.

## Concepts Demonstrated

- Socket programming
- UDP networking
- Client-server architecture
- Network byte order
- Binary communication protocols
- Game session management
- Signal handling
- Dynamic memory allocation
- Pointer manipulation
- File processing

## Compilation

Compile the server:

    gcc -Wall -Werror hw4-main.c hw4.c -o hw4.out

Compile the client:

    gcc -Wall -Werror hw4-client.c -o hw4-client.out

## Usage

Start the server:

    ./hw4.out 12345 knuth.txt 5757 1

From another terminal, create a new game:

    ./hw4-client.out localhost 12345 NEW

Submit guesses using the assigned game token:

    ./hw4-client.out localhost 12345 1 which
    ./hw4-client.out localhost 12345 1 there

Guess results use uppercase letters for correct
positions, lowercase letters for misplaced letters,
and hyphens for absent letters.

Each game allows six valid guesses.

To shut down the server, send SIGUSR1 to its
process. The server displays game statistics
and the words played.

This coursework implementation is intended for
local testing rather than public deployment.
