# Bus Management System

A small, modular C console application for managing buses and seat
reservations.

## Features

- View buses and a 32-seat availability map.
- Book and cancel seats with range and availability checks.
- Add buses after staff login.
- Friendly text and number prompts that handle invalid input.
- Focused tests for bus capacity, bus selection, and reservations.

Bus and reservation information is kept in memory and is cleared when the
program exits. The staff accounts in `src/auth.c` are demonstration credentials;
replace them with secure credential storage before using the application for
real accounts.

## Project Layout

```text
Bus-Management-System/
|-- .github/workflows/build.yml  # Build and test on GitHub Actions
|-- include/                     # Shared interfaces (header files)
|-- src/                         # Application and feature implementations
|-- tests/                       # Focused C tests
|-- bin/                         # Generated programs (ignored by Git)
|-- build.ps1                    # Windows PowerShell build and run helper
|-- Makefile                     # Build, run, test, and clean commands
`-- README.md
```

## Requirements

- GCC with C11 support
- GNU Make for the `make` commands

## Build and Run on Windows

```powershell
.\build.ps1
.\build.ps1 -Run
```

Run the tests on Windows:

```powershell
.\build.ps1 -Test
```

## Build and Run with GNU Make

```sh
make
make run
```

Run the tests:

```sh
make test
```

## Clean Generated Files

```sh
make clean
```
