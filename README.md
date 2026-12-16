Fast concurrent log parser written in modern C++ that processes large files across multiple threads.

# Multithreaded Log Processor

Multithreaded Log Processor is a fast C++ command line tool that counts INFO, WARN, and ERROR lines in massive log files. It uses byte-range chunking and partial-line boundary correction to parse files concurrently across CPU threads.

## Features

- Byte-range chunking divides work across available CPU cores.
- Partial-line boundary correction aligns chunks to complete newline boundaries.
- GoogleTest test suite verifies correctness across standard and edge cases.
- Makefile builds both the main binary and tests with optimization flags.

## Usage

1. Run `python scripts/generate_large_log.py` to generate a sample log file.
2. Run `make` to compile binaries and run tests via `make test`.
3. Run `bin/log_processor --single data/large_sample.log` for single threaded parsing.
4. Run `bin/log_processor --multi data/large_sample.log` for multithreaded parsing.

![Speedup Chart](images/speedup_chart.png)

