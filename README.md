# DSA Assignment 3 — Ride-Hailing Dispatch System

**University of Haripur | Department of Information Technology**  
**Course:** Data Structures and Algorithms (Post-Midterm Assignment 3)

## Student Information
- **Full Name:** Sufiyan Raza
- **Roll Number:** `F24-0686`
- **Assignment:** Assignment 3
- **Assigned System (`U = 6`):** Ride-Hailing Dispatch System

---

## Personalized Parameters
From roll number `F24-0686`:
- `RR = 86` (last two digits)
- `T = 8` (tens digit)
- `U = 6` (units digit)
- **Number of Records (`N`):** `8 + (86 mod 5) = 9`
- **Record IDs:** `8601` to `8609` (Record 1 = `Sufiyan Raza`)
- **Priority Formula:** `Priority(k) = ((k * (U + 2) + T) mod 3) + 1`
- **VIP Record ID:** `8699` (Priority `1`)
- **Existing SearchID:** `8606` (`86` followed by `(86 mod 9) + 1`)
- **MissingID:** `8600` (`86` followed by `00`)

---

## Project Structure
```text
DSA-Assignment-3-F24-0686/
├── README.md
├── Source_Code/
│   └── Assignment3.cpp
└── Screenshots/
    ├── Code/
    │   ├── 01_Code_Part1_Queue.png
    │   ├── 02_Code_Part2_PriorityQueue.png
    │   ├── 03_Code_Part3_Deque.png
    │   └── 04_Code_Part4_Search_Main.png
    └── Output/
        ├── 01_Output_Part1_Queue.png
        ├── 02_Output_Part2_PriorityQueue.png
        ├── 03_Output_Part3_Deque.png
        └── 04_Output_Part4_Search.png
```

---

## Implemented Data Structures & Operations
All data structures are implemented from scratch in C++ without using STL containers (`std::queue`, `std::deque`, `std::priority_queue`, `std::list`, `std::sort`, `std::binary_search`, etc.).

1. **Part 1 — Queue (Singly Linked List, FIFO):**
   - `enqueue()`, `dequeue()`, `front()`, `isEmpty()`, `display()`
   - Enqueues all 9 ride requests, dequeues the first 3 while showing front/rear/size, and demonstrates empty-queue underflow handling.
2. **Part 2 — Priority Queue (Sorted Singly Linked List):**
   - `insert()`, `removeMin()`, `display()`
   - Maintains ascending priority (`1` Highest -> `2` Medium -> `3` Normal) and preserves FIFO order for equal-priority rides.
3. **Part 3 — Deque (Doubly Linked List):**
   - `insertFront()`, `insertRear()`, `deleteFront()`, `deleteRear()`, `display()`
   - Inserts all 9 records at the rear, inserts VIP ride `8699` at the front, removes from rear and front, and displays state after each step.
4. **Part 4 — Searching (Unsorted & Sorted Arrays):**
   - `linearSearch()`, `bubbleSortByID()`, `binarySearch()`
   - Searches for `8606` (found) and `8600` (not found), tracking comparison counts and `low` / `mid` / `high` values at each binary search iteration.

---

## Compilation & Execution
```bash
g++ -std=c++17 Source_Code/Assignment3.cpp -o Assignment3
./Assignment3
```

---

## Screenshots Preview

### Code
![Code Part 1](Screenshots/Code/01_Code_Part1_Queue.png)
![Code Part 2](Screenshots/Code/02_Code_Part2_PriorityQueue.png)
![Code Part 3](Screenshots/Code/03_Code_Part3_Deque.png)
![Code Part 4](Screenshots/Code/04_Code_Part4_Search_Main.png)

### Output
![Output Part 1](Screenshots/Output/01_Output_Part1_Queue.png)
![Output Part 2](Screenshots/Output/02_Output_Part2_PriorityQueue.png)
![Output Part 3](Screenshots/Output/03_Output_Part3_Deque.png)
![Output Part 4](Screenshots/Output/04_Output_Part4_Search.png)
