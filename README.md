# C-CPP-Notes

A personal repo tracking my C and C++ studies — code examples, exercises, and notes from working through programming books. I'm currently reading *A Tour of C++* (Stroustrup) and plan to read *Computer Systems: A Programmer's Perspective* (Bryant and O'Hallaron) to complement my Systems Programming coursework.


### Parallel Study Tracks

| Track | Focus | Primary Resources |
|---|---|---|
| **C++ Foundations** | Modern C++ fluency for systems-level work | *A Tour of C++* (3rd Ed., Stroustrup) · cppreference · learncpp |
| **Algorithms & Interview Prep** | Pattern recognition and algorithmic fluency | *Beyond Cracking the Coding Interview* (2025) · NeetCode · LeetCode |
| **Systems Programming** | How code executes at the hardware level | *Computer Systems: A Programmer's Perspective* · MIT Missing Semester |
| **AI Research** | Explainable AI, neural explanations, LLMs | AIEA Lab — UC Santa Cruz (CMPM 118S) |
| **Full-Stack Development** | Production application engineering | Tech4Good Lab — UC Santa Cruz |
| **Agentic Coding** | AI-augmented development workflows | NVIDIA NemoClaw stack — continued exploration |

---

**Resources**
- *Programming Massively Parallel Processors* — Kirk and Hwu
- NVIDIA CUDA C++ Programming Guide
- CoffeeBeforeArch CUDA tutorials

**Planned Project**

**[Neural Inference Engine](https://github.com/Kurisuo)** *(C++ / CUDA)* — A from-scratch forward-pass inference engine implementing matrix multiplication, ReLU, and Softmax without ML libraries. CUDA port planned with shared memory tiling for GPU acceleration.

## How I'm Using This Repo

This repo is organized by topic into six top-level directories:

**`c-systems/`** — C language foundations and systems programming coursework (CSE 130):
- `beejs-guide/` — Notes from *Beej's Guide to C Programming* (pointers, memory, `sizeof`).
- `file-io/` — Unix file I/O syscalls and storage-class examples.
- `systems-review/` — Exam study guides covering OS abstractions, performance, caching, and security.

**`cpp/`** — Modern C++ foundations, STL, and memory management:
- `tour-of-cpp/` — Chapter-by-chapter notes and code examples from *A Tour of C++* (Stroustrup).
- `stl-and-memory/` — Standalone STL notes and custom heap allocation tracking.

**`dsa/`** — Data structures, algorithms, and interview preparation (*Beyond Cracking the Coding Interview*):
- Top-level notes for interview checklists and Big-O complexity (`interview-prep-notes.txt`, `big-o-efficiency.txt`).
- Pattern-based subdirectories: `hash-tables/`, `linked-lists/`, `graphs/`, and `queues/`.

**`concurrency/`** — Parallel and concurrent programming across C, C++, and hardware performance:
- `concepts/` — Language-agnostic parallel programming patterns and pseudocode.
- `c-pthreads/` — POSIX threads, processes vs. threads, mutexes, and condition variables.
- `c-semaphores/` — Counting semaphores, turnstiles, and barriers in C.
- `c-software-locks/` — Non-mutex algorithms (Strict Alternation, Dekker, Lamport's Bakery) and monitors.
- `cpp-threads/` — C++ `std::thread` drills, chunk partitioning, producer-consumer, and `thread_local`.
- `cpp-atomics-and-locks/` — Atomics, CAS lock-free bank account progression, RMW spinlocks, queue locks (Anderson, CLH), and sense-reversing barriers.
- `cache-and-performance/` — False sharing and cache-locality matrix multiplication comparisons (`i-j-k` vs. `i-k-j`).

**`gpu-cuda/`** — CUDA kernel syntax, warps, thread/block indexing, and GPU programming notes (Johns Hopkins Specialization / PMPP).

**`misc/`** — Non-C/C++ notes and coursework utilities (`ai-ml/`, `yaml/`, `physics-labs/`).

Major projects live in their own repositories.