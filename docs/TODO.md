# C++ Key-Value Database Project

Build a small command-line database that stores key-value pairs. Work through
the milestones in order; get each one working before moving on. Write the
implementation yourself and use this list to track progress.

## 1. In-memory database

- [ ] Choose and document the value types the first version will support.
- [ ] Store entries by key using a suitable standard-library container.
- [ ] Implement setting a value for a key, including replacing an existing value.
- [ ] Implement looking up a key and reporting when it does not exist.
- [ ] Implement deleting a key and reporting whether it existed.
- [ ] Implement listing all stored keys and values.
- [ ] Try empty keys and values, duplicate keys, and keys that do not exist.

**Done when:** The database can be used in one run of the program, and all
operations behave consistently for both existing and missing keys.

## 2. Command-line interface

- [ ] Read commands repeatedly until the user chooses to quit or reaches end of
  input.
- [ ] Support `SET`, `GET`, `DELETE`, `LIST`, and `QUIT` commands.
- [ ] Separate reading input, parsing commands, and performing database
  operations into understandable parts.
- [ ] Handle unknown commands, missing arguments, and extra arguments with a
  useful message instead of crashing.
- [ ] Decide how values containing spaces are entered and parsed.

**Done when:** A user can perform multiple operations in one session, and bad
input produces a helpful response.

## 3. Save and load data

- [ ] Choose a file format for storing entries and document its rules.
- [ ] Save the database to a file when appropriate, such as when quitting.
- [ ] Load saved entries when the program starts.
- [ ] Handle a missing data file as a first-run case.
- [ ] Handle file read/write failures and malformed data without silently
  corrupting the in-memory database.
- [ ] Test values containing spaces and other characters your format needs to
  support.

**Done when:** Entries are still available after closing and reopening the
program, and file errors are reported clearly.

## 4. Reliability and maintainability

- [ ] Use standard-library types and resource management rather than owning raw
  pointers.
- [ ] Keep command parsing, database behavior, and file persistence in separate
  responsibilities.
- [ ] Make error cases explicit and consistent.
- [ ] Add tests for commands, database operations, and loading/saving data.
- [ ] Check behavior for empty input, duplicate keys, missing keys, malformed
  files, and failed file access.

**Done when:** Core behavior can be checked repeatably, and failures do not
leave the program in an unexpected state.

## 5. Indexing and extra queries

- [ ] Add a command to find keys by prefix.
- [ ] Add a command to count stored entries.
- [ ] Define whether listing and prefix results have a stable order.
- [ ] Check that query results are correct after setting and deleting entries.

**Done when:** The new queries work for empty results, many results, and after
updates to the database.

## Optional challenges

- [ ] Support more than one value type; decide how types are represented in the
  file format.
- [ ] Add `BEGIN`, `COMMIT`, and `ROLLBACK` transaction commands.
- [ ] Add a write-ahead log so committed changes can be recovered after an
  interrupted run.
- [ ] Compact persisted data to remove obsolete entries.
- [ ] Support safe access from multiple threads.
- [ ] Measure performance and compare different storage or indexing choices.

## Learning notes

Use this space to record questions, concepts to revisit, and design decisions.

- Questions:
- Concepts learned:
- Decisions and reasons:
