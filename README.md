# OS Project: Producer-Consumer

**Author:** Ahmed Ali  
**Registration number:** 232000199

Four C programs demonstrate producer-consumer communication through text files using three POSIX threads: a creator, a producer and a consumer.

| Program | Shared files | Synchronization |
| --- | --- | --- |
| `232000199-task1-initial.c` | One file | Initial race-condition demonstration |
| `232000199-task1-mutex.c` | One file | Two semaphores: `mutex`, `file_ready` |
| `232000199-bonus-initial.c` | Two reusable files | Initial lost/overwritten/repeated-data demonstration |
| `232000199-bonus-mutex.c` | Two reusable files | Three semaphores: `mutex`, `empty`, `full` |

Each corrected program transfers 100 integers between 0 and 99. Each bonus shared file holds at most three lines. Random values change between runs.

## Build

Requirements: Linux, GCC and Make. Run this command from the repository root:

```bash
make
```

The Makefile compiles with `-pthread` and creates the `bin` and `runs` directories. Generated executables and run data are excluded from Git.

## Run each program separately

Run each command from the repository root. Parentheses keep each program in its own run directory without changing the current shell directory.

### Basic initial

```bash
(cd runs/task1-initial && ../../bin/task1_initial)
```

### Basic mutex

```bash
(cd runs/task1-mutex && ../../bin/task1_mutex)
```

### Bonus initial

```bash
(cd runs/bonus-initial && ../../bin/bonus_initial)
```

### Bonus mutex

```bash
(cd runs/bonus-mutex && ../../bin/bonus_mutex)
```

The normal console output contains only consumer integers. Initial versions intentionally demonstrate synchronization problems; `bonus_initial` can return status 1 with `MISMATCH`.

## Verify the corrected programs

Run the corrected version first, then check its files:

```bash
wc -l runs/task1-mutex/numbers.txt runs/task1-mutex/consumed.txt
diff runs/task1-mutex/numbers.txt runs/task1-mutex/consumed.txt && echo "BASIC IDENTICAL"
```

```bash
wc -l runs/bonus-mutex/produced.txt runs/bonus-mutex/consumed.txt
diff runs/bonus-mutex/produced.txt runs/bonus-mutex/consumed.txt && echo "BONUS IDENTICAL"
cat runs/bonus-mutex/verification.txt
```

Each compared file should have 100 lines. Matching counts and exact ordered values confirm agreement for that run. The corrected bonus should also report `VERIFIED`; its two shared files are empty after consumption. Equal sums alone are insufficient to prove ordered agreement.

## Documents and evidence

- [Presentation](<OS presentation.pptx>): basic task, bonus, critical sections and terminal output.
- [Project report](<OS project report.pdf>): a separate explanation and run instructions for each program.
- [Questions and answers](question.pdf): six discussion questions about semaphores, batching and verification.
- `screenshots/`: original terminal captures used in the presentation. Captures from different runs can contain different random values.

The PDF command examples use the local folder name `$HOME/os project`. The commands above work from any checkout directory after `make`.
