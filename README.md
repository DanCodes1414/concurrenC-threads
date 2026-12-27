*This project has been created as part of the 42 curriculum by dqureshi*

---

## Description
Codexion is all about threads and mutexes. Given some conditions/constraints, the coders will try to acquire adjacent dongles in order to compile their code. Burnout, starvation and deadlocks must be avoided.

---

## Instructions

**To compile:**

```bash
make
```

### Usage
Once you have run `make`, you can starting testing the program.

You can also run `make lint` to ensure the code is fully norminette compliant.

```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

```bash
./codexion 4 1000 200 100 150 5 50 edf
```

The program can also be tested with valgrind:

```bash
valgrind ./codexion 4 1000 200 100 150 5 50 edf
```

```bash
./codexion --tool=helgrind 4 1000 200 100 150 5 50 edf
```

```bash
./codexion --tool=drd 4 1000 200 100 150 5 50 edf
```

---

## Algorithm & Structure
* A struct is created for the coder, dongle, config, and simulation. The coder holds information about the compiles and queueing for each coder. The dongle has acquired status and time of release. The config holds the args passed when running the program. The simulation holds the coders, dongles, config, running status, and finally the acquisition mutex+condition.
* The threads are created with the manager/worker model where the main thread creates all the threads for each coder and a thread for the monitor.
* The coders start by queuing to acquire both dongles simultaneously. If both dongles are available and the coder has priority over other queued coders, then the dongles `acquired` status will be updated and compiling will be started. Otherwise, the coder will wait for a `pthread_cond` signal and check again.

---

## Blocking Cases Handled
* __Deadlock Prevention__: A coder does not acquire any dongle until both the left and right dongles are available.
* __Coffman's Condition__: The 4 conditions that simultaneously required in order for deadlocks to occur.
    * Mutual Exclusion -> A resource(dongle) that can only be aquired/used by one process(coder) at a time.
    * Hold & Wait -> When a process(coder) holds on to a resource(dongle) and is waiting for another resource(dongle) to be available.
    * No Preemption -> A process(coder) cannot steal a resource(dongle) from another process(coder). The process(coder) that holds the resource(dongle) must voluntarily release it.
    * Circular wait -> A process(coder) holds a resource(dongle) needed by another process(coder) which holds a resource(dongle) needed by the first process(coder), creating a circular dependancy.
* __Starvation Prevention__: This is prevented using the FIFO/EDF scheduler. All coders will eventually get the highest priority.
* __Cooldown Handling__: Cooldown time is added to the dongle release_time when checking if the dongle is available.
* __Burnout Detection__: A monitor thread continuously loops through the coders and checks for burnout. The moment burnout is detected, the simulation->stop boolean is updated.
* __Log Serialization__: A mutex in the simulation struct must be acquired to log messages.

---

## Thread Synchronization Mechanisms
`pthread_t`, `pthread_mutex_t` and `pthread_cond_t` are types that contain a thread, mutex and condition objects respectively. There are 3 ways the threads communicate between each other:
1. The dongle has an `acquired` field that the coder threads use to check if the dongle is available. A mutex must be acquired before the `acquired` field can be accessed. This prevents a coder from reading data that is simultaneously updated by the dongle. The same applies for the simulation's `stopped` field and the coder's compile details.
2. The mutex needs to be aquired before some action can be run, as is the case with the simulation's `loggerer` field.
3. Using conditionals, the coder waits for a signal from another thread before continuing.

---

## Limitations:
* The max number of coders allowed might be significantly less than the value returned by `int	get_max_coders(void)`. This is due to CPU or memory limits that may be less than the nproc max-threads limit. May program will throw an error if the CPU/memory limits have been reached.

---

## Resources
* [Enums in C](https://alexanderobregon.substack.com/p/enums-and-typedef-in-c-explained)
* [POSIX Threads Programming](https://www.linux.ime.usp.br/~daniloss/TCC/anexos/POSIX%20Threads%20Programming.pdf)
* [Valgrind Docs](https://valgrind.org/docs/manual/manual.html)


## AI Usage
* Claude CLI was used to create the timespec to t_ms_time converters.
* Claude CLI was used to create the sim_sleep() function and replace usleep() with sim_sleep(), so sleeps can be interrupted when a coder is burned out.