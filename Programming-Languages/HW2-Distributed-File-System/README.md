# Distributed File System

**Course:** CSCI 4430 – Programming Languages  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Fall 2024  
**Language:** Erlang

## Overview

A distributed file service simulation that uses concurrent
Erlang processes and message passing to store and retrieve
replicated files across a ring of file servers.

## Features

- Directory service for coordinating file requests
- Filename hashing and server assignment
- Configurable file replication
- File creation and retrieval
- Simulated server deactivation and replica fallback
- Missing-file error handling
- Local and multi-node execution
- Automated replication and retrieval tests

## Program Structure

- `main.erl` – Directory service, file servers, and client functions.
- `util.erl` – Course-provided file and hashing helpers, with string support.
- `input/` – Sample files used for storage and retrieval.
- `tests/smoke_test.erl` – Local and distributed smoke tests.

The program creates server storage and download
directories during execution.

## Concepts Demonstrated

- Concurrent programming
- Actor-style process communication
- Message passing
- Distributed computing
- Hash-based file placement
- Data replication
- Asynchronous execution
- Simulated service unavailability

## Compilation

Requires Erlang/OTP.

    erlc main.erl util.erl

## Usage

Start the Erlang shell:

    erl

Initialize four file servers with a replication
factor of two:

    main:start_dir_service(4, 2).

Create and retrieve a sample file:

    main:create("a.txt").
    main:get("a.txt").

Allow file creation to finish before retrieval.
Files are read from `input/`, replicated under
`servers/`, and retrieved into `downloads/`.

Test replica fallback after creating the file:

    Primary = util:hashFileName("a.txt", 4).
    main:deactivate(list_to_atom("fs" ++ integer_to_list(Primary))).
    main:get("a.txt").

Test missing-file handling:

    main:get("missing.txt").

Exit the service and shell:

    main:quit().
    q().

### Distributed Mode

Open six terminals in the project directory and
start one Erlang node in each terminal:

    erl -sname fs0@localhost -setcookie hw2_demo
    erl -sname fs1@localhost -setcookie hw2_demo
    erl -sname fs2@localhost -setcookie hw2_demo
    erl -sname fs3@localhost -setcookie hw2_demo
    erl -sname ds@localhost -setcookie hw2_demo
    erl -sname client@localhost -setcookie hw2_demo

Start the directory service from the directory node:

    main:start_dir_service(4, 2).

Issue file creation and retrieval commands from the
client node.

Distributed mode assumes a shared working directory
on one machine. Server deactivation simulates an
unavailable server rather than a crashed node.

### Testing

    erlc main.erl util.erl tests/smoke_test.erl
    erl -noshell -s smoke_test run -s init stop
