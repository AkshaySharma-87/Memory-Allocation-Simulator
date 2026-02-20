# 🧠 Memory Allocation Strategy Simulator (C)

A C-based simulator implementing and comparing classical memory allocation strategies used in operating systems.

This project analyzes:

- First Fit
- Best Fit
- Worst Fit

under randomized workloads and evaluates their performance in terms of traversal cost, failure rate, and fragmentation.

---

## 📄 Documentation

📘 Detailed technical report available here:

```
docs/report.pdf
```

The report includes:
- System design
- Experimental setup
- Performance metrics
- Observations and conclusions

---

## 📌 Features

✔ Linked-list based memory model  
✔ Block splitting and merging  
✔ First Fit, Best Fit, Worst Fit  
✔ Random workload simulation  
✔ PID tracking system  
✔ Performance counters  
✔ Failure tracking  
✔ External fragmentation analysis  
✔ Automated strategy comparison  

---

## 🏗 Memory Representation

```c
struct memoryblock {
    int start;
    int size;
    int isFree;
    int ProcessId;
    struct memoryblock* next;
};
```

---

## 📊 Performance Metrics

- Average traversal steps per allocation
- Failed allocation count
- Total free memory
- Largest free block
- External fragmentation

External Fragmentation:

```
Total Free Memory - Largest Free Block
```

---

## 🔬 Experimental Mode

The simulator includes an automated experiment runner:

```c
runExperiment(&memory, memorySize, operations);
```

This function:
1. Resets performance counters
2. Initializes memory
3. Runs workload for each strategy independently
4. Displays comparative statistics

---

## 📁 Project Structure

```
Memory-Simulator/
│
├── docs/
│   └── report.pdf
│
├── include/
│   ├── memory.h
│   └── randomallocator.h
│
├── src/
│   ├── main.c
│   ├── memory.c
│   └── randomallocator.c
│
├── Makefile
└── README.md
```

---

## 🛠 Compilation

Using GCC:

```bash
gcc src/main.c src/memory.c src/randomallocator.c -o simulator
./simulator
```

Or using Makefile:

```bash
make
./memory_simulator
```

---

## 🧠 Concepts Demonstrated

- Dynamic memory management in C
- Linked list manipulation
- Fragmentation analysis
- Performance benchmarking
- Experimental simulation design
- Operating systems memory allocation algorithms

---

## 🚀 Future Improvements

- Next Fit implementation
- Buddy Allocator
- CSV result export
- Graph plotting
- Large-scale benchmarking

---

## 👨‍💻 Author

Akshay
B.Tech ECE  
Systems Programming & Operating Systems Enthusiast
