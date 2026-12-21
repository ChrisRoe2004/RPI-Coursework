# Distributed File System

An Erlang implementation of a replicated file service developed for a Programming Languages course at Rensselaer Polytechnic Institute. The project uses concurrent processes, message passing, and a ring of file servers to store and retrieve replicated files.

## Features

- A directory service hashes filenames to determine the primary server.
- Files are copied to successive servers in a ring according to the replication factor.
- Requests can be forwarded when a server is deactivated or does not have the requested file.
- Unavailable files produce an empty `.err` file.
- Runs in one Erlang VM or across named Erlang nodes on localhost.

This is a coursework simulation of a distributed file service. Deactivation models an unavailable server that can still forward messages; it does not implement recovery from a crashed node. Distributed mode assumes a shared working directory on one machine.

## Requirements

- Erlang/OTP (tested with OTP 27)

No Maven, Java, or SALSA installation is required.

## Run locally

From the project directory, compile the source and open the Erlang shell:

```bash
erlc main.erl util.erl
erl
```

Enter the following commands one at a time, including the periods:

```erlang
main:start_dir_service(4, 2).
main:create("a.txt").
main:get("a.txt").
```

The first command starts four servers with a replication factor of two. The source files are in `input/`. Stored copies appear in `servers/fs0/` through `servers/fs3/`, and the retrieved file appears in `downloads/a.txt`. Creation is asynchronous; allow the copies to finish before examining the filesystem.

To see replica fallback, identify and deactivate the primary server:

```erlang
Primary = util:hashFileName("a.txt", 4).
main:deactivate(list_to_atom("fs" ++ integer_to_list(Primary))).
main:get("a.txt").
```

Try retrieving a nonexistent file:

```erlang
main:get("missing.txt").
```

This creates `downloads/missing.txt.err`.

Stop the service and then exit the Erlang shell:

```erlang
main:quit().
q().
```

Use plain filenames without directory separators. Generated files remain on disk between runs; start with a fresh copy if you want to examine an empty server state.

## Run across multiple Erlang nodes

Compile the code as above. Open six terminals, all in the same project directory. Run one command per terminal, starting the four file server VMs first:

```bash
erl -sname fs0@localhost -setcookie hw2_demo
erl -sname fs1@localhost -setcookie hw2_demo
erl -sname fs2@localhost -setcookie hw2_demo
erl -sname fs3@localhost -setcookie hw2_demo
erl -sname ds@localhost -setcookie hw2_demo
erl -sname client@localhost -setcookie hw2_demo
```

In the directory service shell (`ds@localhost`):

```erlang
main:start_dir_service(4, 2).
```

In the client shell, run `main:create("a.txt").` and `main:get("a.txt").` just as in local mode. Run `main:quit().` to stop the service, then `q().` in each shell to exit its VM.

## Tests

Run the local smoke test from the project directory:

```bash
erlc main.erl util.erl tests/smoke_test.erl
erl -noshell -s smoke_test run -s init stop
```

The test uses a temporary working directory and checks the bundled sample inputs, replication count, byte-for-byte retrieval, missing files, replica fallback, and single-server mode.

For the distributed smoke test, use a fresh copy of the project with no existing server or download data. Compile the test, start the four file server nodes and the directory service as described above, and enter `main:start_dir_service(4, 2).` in the directory shell. Instead of starting an interactive client, run:

```bash
erl -noshell -sname client@localhost -setcookie hw2_demo -s smoke_test run_distributed -s init stop
```

This checks replication, retrieval, missing-file handling, replica fallback, and process shutdown across the named nodes. Close the remaining Erlang shells afterward.

## Project structure

- `main.erl`: directory service, file servers, and client interface
- `util.erl`: course-provided helper functions, with filename hashing supporting strings as well as atoms
- `input/`: sample text files
- `tests/smoke_test.erl`: local and distributed smoke tests
