# Philosophers — Dining Philosophers Problem in C

> 42 Urduliz — Common Core project

A simulation of the classic **Dining Philosophers** problem using POSIX threads and mutexes. Each philosopher alternates between eating, thinking, and sleeping — without ever starving or deadlocking.

---

## Features

- Multithreaded simulation with one thread per philosopher
- Mutex-based fork synchronization to prevent data races
- Death monitoring thread with precise timestamp tracking
- Configurable number of philosophers, timings, and meal count

## Build & Run

```bash
make
./philo <num_philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [meals]
```

```bash
./philo 5 800 200 200
./philo 5 800 200 200 7
```

## Arguments

| Argument | Description |
|----------|-------------|
| `num_philosophers` | Number of philosophers (and forks) |
| `time_to_die` | Time (ms) before a philosopher dies without eating |
| `time_to_eat` | Time (ms) a philosopher spends eating |
| `time_to_sleep` | Time (ms) a philosopher spends sleeping |
| `[meals]` | Optional: stop when each philosopher has eaten this many times |

## Project Structure

```
philosophers/
├── main.c      # Entry point, argument parsing, thread creation
├── dinner.c    # Philosopher routine (eat/sleep/think loop)
├── monitor.c   # Death and meal completion monitoring
├── clean.c     # Resource cleanup
├── utils.c     # Time and helper utilities
└── philo.h     # Shared header
```

## Technical Highlights

| | |
|---|---|
| Concurrency | POSIX threads (pthread) |
| Synchronization | Mutexes |
| Monitoring | Dedicated watcher thread |

## Skills

`C` `Multithreading` `Mutexes` `Concurrency` `Unix` `POSIX`

---

## Academic Integrity

This repository is shared for **educational and portfolio purposes only**.

**For 42 students:**
- Do not copy this code for your own project submissions
- Use it as a reference to understand concepts and approaches
- Write your own original solution — that is the only way to actually learn

*42's core values are learning through practice, peer collaboration, and genuine problem-solving.*

---

## License

MIT — see [LICENSE](LICENSE) for details.
Copyright (c) 2026 Eneko Muñoz Bordona
