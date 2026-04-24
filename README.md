*This project has been created as part of the 42 curriculum by ssugaya*

# Description

`philo` is the mandatory part of the 42 `Philosophers` project. The goal is to model the dining philosophers problem with POSIX threads and mutexes while respecting strict timing constraints, avoiding data races, and stopping the simulation as soon as a philosopher dies or everyone has eaten enough times.

In this implementation, each philosopher is a thread, each fork is protected by its own mutex, shared simulation state is protected by a dedicated mutex, and output is serialized with a print mutex so log lines never overlap.

# Instructions

## Build

```sh
cd philo
make
```

## Run

```sh
cd philo
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

## Examples

```sh
./philo 5 800 200 200
./philo 5 800 200 200 7
```

## Behavior

- `number_of_philosophers`: number of threads and forks
- `time_to_die`: maximum time in milliseconds without starting a meal
- `time_to_eat`: time spent eating while holding two forks
- `time_to_sleep`: time spent sleeping
- `number_of_times_each_philosopher_must_eat`: optional stop condition

# Technical Choices

- Even and odd philosophers take forks in different orders to avoid circular deadlock.
- A monitor thread checks starvation and the optional meal-count completion condition.
- Custom sleeping uses short intervals so the program can react quickly to simulation end and keep death logging accurate.

# Resources

- POSIX Threads Programming
- `pthread_create(3)`, `pthread_join(3)`, `pthread_mutex_lock(3)`
- `gettimeofday(2)` and `usleep(3)`
- The dining philosophers problem overview from operating systems literature

AI was used to help review the current implementation, identify race-condition and timing risks, and draft targeted fixes and documentation. The final code was then checked locally by compiling and running representative cases for the mandatory part.
