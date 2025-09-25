# 🍽️ Philosophers - 42 School Project

A multithreading and synchronization project that simulates the classic **Dining Philosophers Problem** using threads and mutexes in C.

## 📋 Table of Contents

- [About](#about)
- [The Problem](#the-problem)
- [Installation](#installation)
- [Usage](#usage)
- [Program Arguments](#program-arguments)
- [Implementation Details](#implementation-details)
- [Project Structure](#project-structure)
- [Key Concepts](#key-concepts)
- [Testing](#testing)
- [Author](#author)

## 🎯 About

The Philosophers project is part of the 42 School curriculum, designed to teach students about:
- **Multithreading** with pthreads
- **Mutex synchronization** to prevent race conditions
- **Resource sharing** and deadlock prevention
- **Time management** in concurrent programming

## 🤔 The Problem

The Dining Philosophers Problem is a classic synchronization problem in computer science:

- **N philosophers** sit around a circular table
- Each philosopher alternates between **thinking**, **eating**, and **sleeping**
- There are **N forks** on the table (one between each pair of philosophers)
- A philosopher needs **2 forks** (left and right) to eat
- Philosophers cannot communicate with each other
- The simulation stops when a philosopher **dies of starvation**

### Rules:
- Each philosopher must eat, sleep, and think
- A philosopher dies if they don't eat within `time_to_die` milliseconds
- Philosophers cannot speak to each other
- Each fork can only be used by one philosopher at a time

## 🚀 Installation

```bash
# Clone the repository
git clone https://github.com/MMMBenchahyd/Philosophers.git
cd Philosophers

# Compile the project
make

# Clean object files
make clean

# Clean everything
make fclean

# Recompile everything
make re
```
## Usage
```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```
### Example
```bash
# 4 philosophers, die in 410ms, eat for 200ms, sleep for 200ms
./philo 4 410 200 200

# 5 philosophers, die in 800ms, eat for 200ms, sleep for 200ms, each must eat 7 times
./philo 5 800 200 200 7

# Test case: Should not die
./philo 4 410 200 200

# Test case: Should die
./philo 4 310 200 200
```
