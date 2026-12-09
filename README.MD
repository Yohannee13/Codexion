*This project has been created as part of the 42 curriculum by yoandria.*

# Codexion

## Description

Codexion is a concurrency simulation written in C with POSIX threads. A number of coders sit in a circle, with one USB dongle between each pair of neighbours (as many dongles as coders). Every coder repeats the same cycle: compile, then debug, then refactor, then immediately try to compile again. Compiling needs **both** neighbouring dongles at once. A coder who goes too long without starting a compile burns out, and the simulation stops at the first burnout, or when every coder has compiled the required number of times.

The goal is to share the dongles without deadlock and without starvation, while keeping the log readable and printing a burnout within 10 ms of when it really happens.

Main features:

- One thread per coder, plus one separate monitor thread.
- Two arbitration policies: `fifo` (earliest request first) and `edf` (earliest deadline first, with deadline = last compile start + `time_to_burnout`).
- A dongle cooldown: after a release, a dongle cannot be taken again for `dongle_cooldown` ms.
- A hand-written binary min-heap used as the waiting queue of each dongle.
- Strict argument validation, no global variables, and all memory, mutexes and condition variables released on every exit path.

## Instructions

Requirements: `Linux distribution` (e.g: "Ubuntu 22.04.5 LTS"), `C compiler` (e.g: "gcc", "clang", ...), `make`, and the pthread library.

```sh
make          # builds ./codexion with cc -Wall -Wextra -Werror -pthread
make clean    # removes the object files
make fclean   # removes the object files and the binary
make re       # fclean, then all
```

Installation: 

```sh
git clone git@github.com:Yohannee13/Codexion.git <folder_name>
cd folder_name
```

Usage:

```sh
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
           time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

| Argument | Meaning | Accepted values |
|---|---|---|
| `number_of_coders` | number of coders, and of dongles | integer >= 1 |
| `time_to_burnout` | ms without a new compile start before burnout | integer >= 1 |
| `time_to_compile` | ms spent compiling (holding both dongles) | integer >= 0 |
| `time_to_debug` | ms spent debugging | integer >= 0 |
| `time_to_refactor` | ms spent refactoring | integer >= 0 |
| `number_of_compiles_required` | compiles each coder must finish for the simulation to end | integer >= 1 |
| `dongle_cooldown` | ms a dongle is unavailable after a release | integer >= 0 |
| `scheduler` | arbitration policy | exactly `fifo` or `edf` |

All numbers must be plain digits that fit in an `int` (no sign, spaces, decimals or trailing characters). Any invalid input prints an error on stderr, starts no thread, and exits with code 1.

Examples:

```sh
./codexion 5 800 200 200 200 3 5 edf
./codexion 4 410 200 200 200 5 0 fifo
./codexion 1 800 100 100 100 2 0 fifo
```

Output is one line per event, with the time in ms since the simulation start:

```
<timestamp_ms> <coder> has taken a dongle
<timestamp_ms> <coder> is compiling
<timestamp_ms> <coder> is debugging
<timestamp_ms> <coder> is refactoring
<timestamp_ms> <coder> burned out
```

Each `is compiling` line is preceded by two `has taken a dongle` lines from the same coder. Nothing is printed after the `burned out` line. The program exits with code 0 when the simulation ends normally (completion or burnout) and with code 1 on invalid arguments or a setup failure.

With a single coder there is a single dongle, so the coder takes it, prints one `has taken a dongle` line, can never compile, and burns out after `time_to_burnout` ms.

## Resources

References:

- POSIX threads man pages: `pthread_mutex_lock(3)`, `pthread_cond_timedwait(3)`, `pthread_create(3)`, and also `gettimeofday(2)` and `usleep(3)`.
- [Manual pages from Arch Linux packages](https://man.archlinux.org/)
- Valgrind (memcheck, helgrind, drd) and ThreadSanitizer documentation.
- The 42 Norm and the Codexion subject (version 1.5).
- [Unix Threads in C - CodeVault](https://www.youtube.com/playlist?list=PLfqABt5AS4FmuQf70psXrsMLEDQXNkLq2)
- [Operating Systems Theory - Core Dumped](https://www.youtube.com/playlist?list=PL9vTTBa7QaQPdvEuMTqS9McY-ieaweU8M)
- [2.6.3 Heap - Heap Sort - Heapify - Priority Queues](https://www.youtube.com/watch?v=HqPJF2L5h9U)
- [Reading 17: Concurrency](https://web.mit.edu/6.005/www/fa14/classes/17-concurrency/)

How AI was used:

- I used an AI assistant (Claude) as a tutor, in stages, with a stop and a "continue" after each one. The assistant could not run commands: I ran every build, test, `norminette` and `valgrind` check myself.
- Design: the assistant proposed options with trade-offs for each decision (deadlock strategy, queue design, keys and tie-breaker, clock and sleep, stop mechanism, argument ranges, single coder). I picked the option each time.
- Tests: the assistant drafted throwaway test programs and a Python log checker (not part of the submission) that I ran and used to find problems.
- Documentation: the assistant drafted this README from the real design.

## Blocking cases handled

**Deadlock prevention (Coffman's conditions).**

- *Mutual exclusion*: kept, because a dongle really is exclusive.
- *No preemption*: kept, because nobody takes a dongle away from a compiling coder.
- *Hold and wait*: **broken**. A coder takes both dongles or none. Under both dongle mutexes it checks that both are free, that their cooldowns are over, and that it is first in line at both, and only then takes them. A coder never holds one dongle while waiting for the other.
- *Circular wait*: **impossible**. A request gets one key (`fifo`: arrival time; `edf`: deadline) and the same key is pushed in the queues of both dongles. Keys, ordered by `(key, coder id)`, form one total order. The waiting coder with the smallest key is therefore first in both its queues, and it is only ever delayed by a dongle that is busy or in cooldown, never by another waiter. The two dongle mutexes of a coder are always locked in ascending index order.

**Starvation prevention.** With `fifo`, requests are served in arrival order. With `edf`, the coder with the earliest deadline (`last_compile_start + time_to_burnout`) is served first, and equal deadlines are broken by the lowest coder id, which keeps the policy deterministic. After a coder compiles, its deadline moves later, so it cannot keep winning ties against its neighbours. This is an argument and a set of tests, not a formal proof: when the parameters are not feasible, burnout is expected.

**Cooldown handling.** When a coder releases its two dongles, each dongle gets its own `available_at = release time + dongle_cooldown`. A coder may take a dongle only when `now >= available_at`. Nobody signals the end of a cooldown, so a waiting coder computes when it ends and uses that time as the timeout of `pthread_cond_timedwait`.

**Precise burnout detection.** A separate monitor thread polls every 1 ms. For each coder it reads the clock first and then, under that coder's mutex, `last_compile_start`, so it can never report a burnout for a coder that started in time. A coder also checks the same deadline under its own mutex before starting a compile (a coder past its deadline never starts), so a late coder cannot hide its own burnout. The burnout line is printed in the same critical section that sets the stop flag. The delay between the real burnout and the printed line should be well under the required 10 ms.

**Log serialization.** Every line is printed under one `log_mtx`, which also protects the stop flag. The timestamp is computed inside the lock, so timestamps never decrease in the output. The stop flag is checked inside the same lock, so nothing can be printed after the burnout line and only one burnout line can ever appear.

Other cases handled:

- *Lost wake-ups*: see the snapshot technique in the next section.
- *Fair start*: coders wait at a start gate, and the simulation clock and every coder's first deadline are set at one common instant after all threads exist.
- *Thread creation failure*: if `pthread_create` fails halfway, the stop flag is set, the threads that exist are joined (they are waiting at the gate and exit), and everything is destroyed.
- *Waking sleepers*: all sleeps and waits are sliced or timed (at most 1 ms), and the monitor also signals every coder when the simulation stops.

## Thread synchronization mechanisms

Only `pthread_mutex_t` and `pthread_cond_t` are used. There is no custom event implementation, and no global variable: all shared state lives in structs reachable from each thread.

| Primitive | How many | What it protects | Held for |
|---|---|---|---|
| `log_mtx` | 1 | stdout, the `stop` flag, the `go` flag, `start_time` | one `printf` or one flag read |
| `dongle[i].mtx` | one per dongle | `held`, `available_at` and the waiting queue (heap) of that dongle | one check or one update |
| `coder[i].mtx` | one per coder | `last_compile_start`, `compile_count`, `wake_seq` of that coder | a few instructions |
| `coder[i].cond` | one per coder | nothing alone: waiting on `coder[i].mtx` until `wake_seq` changes or a timeout | wait time, at most 1 ms |

Fields that are immutable after initialization (parsed parameters, coder ids, dongle indices) need no mutex. The thread handles are written only by the main thread.

Lock discipline: the two dongle mutexes of a coder are locked in ascending index and never together with any other mutex. A coder mutex is never held with another lock, and `log_mtx` is never nested inside any other lock. Because no lock is ever acquired while holding a lock of a different kind, no lock-order deadlock is possible.

Examples of races prevented:

- *Two coders grabbing the same dongle*: both dongles are checked and taken under both dongle mutexes, in one critical section, so the check and the take cannot be interleaved with a neighbour's.
- *Lost wake-up*: before checking, a coder copies its `wake_seq`. A releasing coder first changes the dongle state, then increments the neighbour's `wake_seq` and signals it. If the release lands after the check, `wake_seq` has changed, so the coder skips the wait and checks again. A wake-up cannot be lost.
- *False or hidden burnout*: the monitor reads the clock before locking the coder mutex, and the coder reads its clock under its own mutex when starting a compile. The two sides apply the same test, so they cannot disagree about who is late.
- *Printing after the end*: the stop flag and `printf` share `log_mtx`, so a coder that checks the flag and prints cannot be overtaken by the monitor setting it.

Communication between coders and the monitor:

- Coders to monitor: each coder writes `last_compile_start` and `compile_count` under its own mutex, and the monitor reads them under the same mutex.
- Monitor to coders: the monitor sets `stop` under `log_mtx`, then increments `wake_seq` and signals every coder. Coders also check `stop` at least every millisecond, so they exit promptly. The monitor never touches a dongle mutex.
- Neighbour to neighbour: a coder releasing dongles wakes only its two neighbours, who are the only other users of those dongles.

## Design choices and known limits

- Time uses `gettimeofday` in microseconds, and printed timestamps are in milliseconds. `pthread_cond_timedwait` takes an absolute time on the realtime clock, so one realtime source is used everywhere.
- A compile is counted when it finishes. After reaching the required count, a coder keeps running until the simulation ends so it does not starve its neighbours. If completion and a burnout are found in the same monitor scan, completion wins.
- With `fifo`, two requests in the same microsecond are ordered by coder id.
- The waiting rule can leave dongles idle: a coder blocked at one dongle also blocks the next waiter of the other dongle, so fewer coders compile in parallel than in a perfect schedule. To make it up, we launch threads per waves, priority to coders with odd indexes.
- The 10 ms bound on the burnout line depends on the OS scheduler and the machine load.
