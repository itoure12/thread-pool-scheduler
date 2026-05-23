# Thread Pool Scheduler in C

## Overview

Thread Pool Scheduler in C is a multithreaded task execution system built using POSIX threads (`pthreads`) on Linux. The project implements a thread-safe task queue, a pool of worker threads, synchronization with mutexes and condition variables, and a graceful shutdown mechanism using signals.

Tasks submitted to the pool are automatically distributed across multiple worker threads, allowing concurrent execution and improved performance compared to sequential processing. The project also includes benchmarking and runtime metrics to measure execution time, throughput, and speedup.

This project is designed to demonstrate core systems programming concepts such as concurrency, synchronization, memory management, producer-consumer architecture, and performance analysis in C.

---

## Features

- Multithreaded task execution using POSIX threads (`pthreads`)
- Dynamic thread pool with configurable number of worker threads
- Thread-safe task queue implemented with linked lists
- Producer-consumer architecture for task scheduling
- Synchronization using mutexes and condition variables
- Worker threads sleep efficiently with `pthread_cond_wait`
- Automatic wake-up of workers when new tasks are submitted
- Graceful shutdown handling with `SIGINT` (`Ctrl+C`)
- Safe cleanup of threads, mutexes, condition variables, and allocated memory
- Function pointer based task system for flexible task execution
- Runtime performance metrics collection
- Benchmark comparison between parallel and sequential execution
- Speedup calculation and execution time analysis
- Modular multi-file project structure (`queue`, `thread_pool`, `metrics`, `main`)
- Linux-compatible build system using `Makefile`
- Stress-tested with large numbers of concurrent tasks
- Race condition debugging and synchronization improvements

---

## Architecture

### Project Structure

```
thread_pool/
├── main.c            # Entry point, task submission and signal handling
├── thread_pool.c     # Core thread pool implementation
├── thread_pool.h     # ThreadPool structure and function declarations
├── queue.c           # Thread-safe task queue implementation
├── queue.h           # Task and Queue structures
├── metrics.c         # Benchmarking and performance metrics
├── metrics.h         # Metrics structure and declarations
└── Makefile          # Build automation
```


### How It Works

The program starts in `main.c`, where a thread pool is created with multiple worker threads. Tasks are submitted to the pool using `thread_pool_submit`, which safely inserts them into a shared queue protected by a mutex.

Worker threads run continuously in the background and wait on a condition variable when the queue is empty. When a new task is submitted, a worker is awakened, removes the task from the queue, executes the function associated with the task, updates the metrics, and frees the allocated memory.

The thread pool supports graceful shutdown using `SIGINT` (`Ctrl+C`). When the signal is received, all workers are notified, pending resources are cleaned up safely, and execution metrics are displayed, including execution time and parallel speedup compared to sequential execution.

---

## Getting Started

### Prerequisites

- Linux or WSL (Windows Subsystem for Linux)
- GCC compiler
- Make
- Valgrind (optional, for memory leak detection)

### Installation

Clone the repository and navigate into the project directory:

```bash
git clone https://github.com/itoure12/thread_pool.git
cd thread_pool
```

### Build

Compile the project using `make`:

```bash
make
```

Run the program:

```bash
./thread_pool
```

Clean compiled files:

```bash
make clean
```

Optional — check for memory leaks with Valgrind:

```bash
valgrind --leak-check=full ./thread_pool
```

---

## Usage

Run the executable:

```bash
./thread_pool
```

Example output:
- Tache 2 executee par thread 130390826145472
- Tache 1 executee par thread 130390842930880
- Tache 3 executee par thread 130390834538176
- Tache 4 executee par thread 130390817752768
- Tache 5 executee par thread 130390826145472
- Tache 6 executee par thread 130390842930880
- Tache 7 executee par thread 130390834538176
- Tache 8 executee par thread 130390817752768
- Tache 9 executee par thread 130390826145472
- Tache 10 executee par thread 130390842930880

[METRICS]
- Taches executees : 10
- Temps parallele  : 16 ms
- Temps sequentiel : 50.00 ms
- Speedup          : 3.16x

The output shows tasks being distributed across multiple worker threads in parallel. Each task is executed by one of the worker threads in the thread pool, identified by its thread ID.

At the end of execution, the program displays runtime metrics including:

- Total tasks executed
- Parallel execution time
- Estimated sequential execution time
- Measured speedup achieved using multithreading

---

## Benchmark Results

The thread pool was tested with a workload of 1000 tasks distributed across 8 worker threads. Each task simulated approximately 5ms of work using `usleep(5000)`.

### Benchmark Configuration

| Parameter | Value |
|---|---|
| Tasks Submitted | 1000 |
| Worker Threads | 8 |
| Simulated Work per Task | 5 ms |

### Results

| Metric | Result |
|---|---|
| Parallel Execution Time | 656 ms |
| Sequential Execution Time | 5000 ms |
| Speedup | 7.63x |

### Analysis

The benchmark demonstrates a significant performance improvement when using concurrent task execution compared to sequential processing. With 8 worker threads running in parallel, the thread pool achieved a speedup of approximately 7.63x, showing efficient workload distribution and synchronization between workers. The results also validate the correctness of the producer-consumer architecture, mutex protection, and condition variable coordination implemented in the project.

---

## Technical Details

### Why Mutexes and Condition Variables

The project uses a mutex to protect the shared task queue from concurrent access by multiple threads. Without synchronization, multiple workers could modify the queue simultaneously, causing race conditions and corrupted data structures.

Condition variables were chosen to avoid busy waiting. Instead of continuously checking whether tasks are available, worker threads sleep efficiently using `pthread_cond_wait` and are awakened only when new tasks are submitted. This design improves CPU efficiency and models a classic producer-consumer architecture.

### Memory Management

Each submitted task is dynamically allocated using `malloc` when inserted into the queue. After a worker finishes executing a task, the allocated memory is released with `free`, preventing memory leaks during long executions.

The shutdown process also cleans any remaining queued tasks and releases all allocated resources, including thread arrays, mutexes, and condition variables. The project was tested with Valgrind to verify proper memory cleanup and ensure leak-free execution.

### Graceful Shutdown

The thread pool supports graceful termination using a `SIGINT` signal handler triggered by `Ctrl+C`. When the signal is received, the handler calls `thread_pool_destroy`, which sets a global stop flag and wakes all sleeping worker threads using `pthread_cond_broadcast`.

Each worker checks the stop condition before continuing execution, allowing threads to terminate safely without abruptly interrupting running tasks. The main thread then waits for all workers to finish using `pthread_join` before releasing resources and printing execution metrics.

---

## Author

**Idriss Toure**  
Computer Engineering Student — University of Ottawa  
Interested in systems programming, concurrency, and low-level software development  
GitHub: [itoure12](https://github.com/itoure12)  
LinkedIn: www.linkedin.com/in/idriss-hamad-toure