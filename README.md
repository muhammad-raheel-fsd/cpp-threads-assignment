# Advanced Operating Systems - Threads Quiz

## Overview
This assignment demonstrates **multithreading** concepts in C++ using `std::thread`.

---

# PART 1: THEORY & CONCEPTS

## What is a Thread?

A **thread** is the smallest unit of execution within a process.

```
+--------------------------------------------------+
|                    PROCESS                        |
|                                                   |
|   +----------+  +----------+  +----------+       |
|   | Thread 1 |  | Thread 2 |  | Thread 3 |       |
|   |          |  |          |  |          |       |
|   | Code     |  | Code     |  | Code     |       |
|   | Stack    |  | Stack    |  | Stack    |       |
|   +----------+  +----------+  +----------+       |
|                                                   |
|   SHARED: Memory, Files, Code Section, Heap       |
+--------------------------------------------------+
```

### Process vs Thread

| Feature | Process | Thread |
|---------|---------|--------|
| Memory | Separate memory space | Shared memory space |
| Creation | Heavy (slow) | Light (fast) |
| Communication | IPC needed (pipes, sockets) | Direct (shared variables) |
| Crash | Other processes safe | Can crash whole process |
| Overhead | High | Low |

### Why Use Threads?

1. **Parallelism** - Do multiple things at once on multi-core CPUs
2. **Responsiveness** - UI stays responsive while background work runs
3. **Resource Sharing** - Threads share memory (no IPC overhead)
4. **Performance** - Creating threads is faster than creating processes

---

## Types of Parallelism

### 1. DATA PARALLELISM (Used in this assignment)

Same operation performed on **different chunks of data** simultaneously.

```
DATA: [Student1, Student2, ... Student40]

             SPLIT DATA
                 |
    +------------+------------+
    |            |            |
    v            v            v
+--------+  +--------+  +--------+
|Thread 0|  |Thread 1|  |Thread 2| ...
|        |  |        |  |        |
|Process |  |Process |  |Process |
|Stu 1-10|  |Stu11-20|  |Stu21-30|
|        |  |        |  |        |
|SAME    |  |SAME    |  |SAME    |
|FUNCTION|  |FUNCTION|  |FUNCTION|
+--------+  +--------+  +--------+
    |            |            |
    +------------+------------+
                 |
            MERGE RESULTS
```

**Characteristics:**
- Same function runs in all threads
- Different data in each thread
- Good for: Array processing, image processing, simulations

**Example in this code:**
```cpp
// All threads run the SAME function
void assign_bonus_marks(int thread_id, int start, int end) {
    for (int i = start; i < end; i++) {
        // Process students[i]
    }
}

// But each gets DIFFERENT data range
Thread 0: students[0-9]
Thread 1: students[10-19]
Thread 2: students[20-29]
Thread 3: students[30-39]
```

### 2. TASK PARALLELISM (Not used here, but important to know)

Different operations performed simultaneously (possibly on same data).

```
              INPUT DATA
                  |
    +-------------+-------------+
    |             |             |
    v             v             v
+--------+   +--------+   +--------+
|Thread A|   |Thread B|   |Thread C|
|        |   |        |   |        |
| READ   |   | PROCESS|   | WRITE  |
| FILE   |   | DATA   |   | OUTPUT |
|        |   |        |   |        |
|DIFF    |   |DIFF    |   |DIFF    |
|FUNCTION|   |FUNCTION|   |FUNCTION|
+--------+   +--------+   +--------+
```

**Characteristics:**
- Different functions run in threads
- May work on same or different data
- Good for: Pipelines, producer-consumer patterns

---

## Thread Lifecycle

```
                    +--------+
                    | NEW    |  (Thread created)
                    +--------+
                         |
                         v
                    +--------+
                    | READY  |  (Waiting for CPU)
                    +--------+
                         |
          +--------------+---------------+
          |                              |
          v                              v
     +--------+                    +--------+
     | RUNNING|  <--------------> | BLOCKED|
     +--------+                    +--------+
          |                        (Waiting for
          |                         I/O, lock, etc)
          v
     +--------+
     |FINISHED|
     +--------+
```

---

## C++ Threading Basics

### Creating a Thread

```cpp
#include <thread>

void my_function(int arg) {
    // Thread work here
}

int main() {
    // Create thread that runs my_function with argument 42
    std::thread t(my_function, 42);

    // Wait for thread to finish
    t.join();
}
```

### Key Functions

| Function | Purpose |
|----------|---------|
| `std::thread t(func, args...)` | Create new thread |
| `t.join()` | Wait for thread to finish |
| `t.detach()` | Let thread run independently |
| `t.joinable()` | Check if thread can be joined |
| `std::this_thread::get_id()` | Get current thread's ID |

### Creating Multiple Threads

```cpp
#include <vector>
#include <thread>

int main() {
    std::vector<std::thread> threads;

    // Create 4 threads
    for (int i = 0; i < 4; i++) {
        threads.push_back(std::thread(my_function, i));
    }

    // Wait for all threads to finish
    for (auto& t : threads) {
        t.join();
    }
}
```

---

## Measuring Thread Time

Using `<chrono>` library:

```cpp
#include <chrono>

auto start = std::chrono::high_resolution_clock::now();

// ... do work ...

auto end = std::chrono::high_resolution_clock::now();

// Calculate duration in milliseconds
std::chrono::duration<double, std::milli> duration = end - start;
double time_ms = duration.count();
```

---

## Thread Safety Concepts

### Race Condition

When multiple threads access shared data and at least one modifies it.

```
Thread 1: Read X (X=5)
Thread 2: Read X (X=5)
Thread 1: X = X + 1, Write X (X=6)
Thread 2: X = X + 1, Write X (X=6)  // WRONG! Should be 7
```

### Solutions:

1. **Mutex (Mutual Exclusion)**
```cpp
#include <mutex>
std::mutex mtx;

void safe_function() {
    mtx.lock();
    // Critical section - only one thread at a time
    mtx.unlock();
}
```

2. **Lock Guard (RAII style)**
```cpp
void safe_function() {
    std::lock_guard<std::mutex> lock(mtx);
    // Automatically unlocks when scope ends
}
```

**Note:** Our assignment doesn't need mutexes because each thread works on separate data (no shared writes).

---

# PART 2: ASSIGNMENT QUESTIONS

## Q1: Input Data for 40 Students

**Task:** Create a data structure to store information for 40 students.

**Fields:**
- Name
- Roll Number (1-40)
- Marks
- Bonus Marks

**Implementation:**

```cpp
struct Student {
    string name;
    int roll_no;
    int marks;
    int bonus_marks;
};

Student students[40];
```

---

## Q2: Assign Bonus Marks Using Threads

**Task:** Use multiple threads to assign bonus marks based on this table:

| Marks Range | Bonus Marks |
|-------------|-------------|
| 80-98       | +2          |
| 60-79       | +3          |
| 50-59       | +5          |
| Below 50    | 0           |

**Why these bonus values?**
- Students scoring 50-59 get highest bonus (+5) - encouragement to pass
- Students scoring 60-79 get +3 - moderate encouragement
- Students scoring 80-98 get +2 - already doing well
- Below 50 and 99-100 get nothing

**Implementation:**
```cpp
void assign_bonus_marks(int thread_id, int start, int end) {
    for (int i = start; i < end; i++) {
        int marks = students[i].marks;

        if (marks >= 80 && marks <= 98)
            students[i].bonus_marks = 2;
        else if (marks >= 60 && marks <= 79)
            students[i].bonus_marks = 3;
        else if (marks >= 50 && marks <= 59)
            students[i].bonus_marks = 5;
        else
            students[i].bonus_marks = 0;
    }
}
```

**Thread Distribution:**
```
Thread 0: Students  1-10  (indices 0-9)
Thread 1: Students 11-20  (indices 10-19)
Thread 2: Students 21-30  (indices 20-29)
Thread 3: Students 31-40  (indices 30-39)
```

---

## Q3: Type of Thread Parallelism

**Answer: DATA PARALLELISM**

**Why is this Data Parallelism?**

| Criteria | Our Code |
|----------|----------|
| Same function in all threads? | YES - `assign_bonus_marks()` |
| Different data per thread? | YES - Different student ranges |
| Threads run concurrently? | YES - All 4 run at same time |

**Time Measurement:**

Each thread measures its own execution time using chrono:
- Thread 0: ~0.0003 ms
- Thread 1: ~0.0003 ms
- Thread 2: ~0.0003 ms
- Thread 3: ~0.0003 ms

The times are very small because:
1. Modern CPUs are fast
2. Simple operations (just if-else)
3. Small dataset (only 10 students per thread)

---

## Q4: Find Min/Max Marks in Each Group

**Task:** For each roll number group, find students with smallest and largest marks.

**Groups:**
| Group | Roll Numbers | Thread |
|-------|--------------|--------|
| 1     | 1-10         | 0      |
| 2     | 11-20        | 1      |
| 3     | 21-30        | 2      |
| 4     | 31-40        | 3      |

**Algorithm:**
```cpp
void find_min_max(int thread_id, int start, int end) {
    int min_marks = INT_MAX;  // Start with largest possible
    int max_marks = INT_MIN;  // Start with smallest possible

    for (int i = start; i < end; i++) {
        if (students[i].marks < min_marks) {
            min_marks = students[i].marks;
            min_idx = i;
        }
        if (students[i].marks > max_marks) {
            max_marks = students[i].marks;
            max_idx = i;
        }
    }
}
```

---

# PART 3: HOW TO RUN

## Compile

```bash
g++ -std=c++11 -o student_threads student_threads.cpp -pthread
```

**Flags explained:**
- `-std=c++11` : Use C++11 standard (required for std::thread)
- `-o student_threads` : Output executable name
- `-pthread` : Link pthread library

## Run

```bash
./student_threads
```

---

# PART 4: SUMMARY

## Key Concepts Covered

| Concept | Description |
|---------|-------------|
| `std::thread` | C++ class for creating threads |
| `thread.join()` | Wait for thread to complete |
| `vector<thread>` | Container for multiple threads |
| Data Parallelism | Same operation on different data |
| `chrono` | Time measurement library |
| Thread Safety | Each thread has separate data range |

## Why 4 Threads?

- 40 students / 4 threads = 10 students per thread
- Clean division of work
- Matches typical number of CPU cores
- Easy to understand and visualize

## What Makes This Code Thread-Safe?

1. **No shared writes** - Each thread writes to different array indices
2. **Independent processing** - Student 5's bonus doesn't depend on Student 25
3. **No need for locks** - Because of points 1 and 2

---

## Quick Reference Card

```
+------------------------------------------+
|          C++ THREADING CHEATSHEET        |
+------------------------------------------+
| #include <thread>                        |
| #include <chrono>                        |
|                                          |
| // Create thread                         |
| std::thread t(function, arg1, arg2);     |
|                                          |
| // Wait for completion                   |
| t.join();                                |
|                                          |
| // Measure time                          |
| auto start = chrono::high_resolution_    |
|              clock::now();               |
| // ... work ...                          |
| auto end = chrono::high_resolution_      |
|            clock::now();                 |
| duration<double,milli> d = end - start;  |
+------------------------------------------+
```
