Multithreaded C++ log processor that parses large log files concurrently to count log levels faster.

Multithreaded Log Processor is a high performance command line tool written in C++ that counts INFO, WARN, and ERROR occurrences in massive text log files. It splits the input file into byte chunks across multiple CPU threads to speed up processing.

The program divides the total file size evenly by the number of available hardware threads. Each thread processes its assigned byte range independently. Threads handle partial boundary lines gracefully by skipping to the next full line. Finally, all thread results are combined into a single summary.

1. Install build essentials and GoogleTest on your system.
2. Run `make` to compile the core application and test suite.
3. Run `python scripts/generate_large_log.py` to create a sample log file.
4. Run `bin/log_processor --single data/large_sample.log` for single threaded mode.
5. Run `bin/log_processor --multi data/large_sample.log` for multi threaded mode.

![Speedup Chart](images/speedup_chart.png)
