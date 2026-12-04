# Hospital Emergency Triage System (Min-Heap Priority Queue)

**Course:** 1BAI303 – Data Structures and Applications · Capstone AAT · 2026–27
**Language:** C · **Core data structure:** binary min-heap stored in an array (hand-written, no STL / library containers)

## 1. The Problem

In a hospital emergency room, patients are **not** treated in the order they arrive. A heart-attack patient who walks in after a patient with a sprained ankle must be seen first. The system must:

- always tell the doctor *who to treat next* instantly,
- accept new patients at any time,
- handle a patient's condition **worsening or improving** while waiting,
- handle patients who **leave** without being seen,
- treat equally severe patients **first come, first served**.

## 2. Why a Min-Heap (and why not something else)

Priority = (severity level, arrival number). Lower severity number = more urgent (1 = Critical … 5 = Non-urgent); ties are broken by the earlier arrival number.

| Alternative | Insert | Get next | Why it loses |
|---|---|---|---|
| Unsorted array / linked list | O(1) | O(n) | Finding the most urgent patient is a full scan every time |
| Sorted array / sorted linked list | O(n) | O(1) | Every admission shifts or walks the list |
| Normal queue (FIFO) | O(1) | O(1) | Ignores severity completely – unsafe |
| BST | O(log n)* | O(log n)* | Can degrade to O(n) when unbalanced; more pointer code for no extra benefit |
| **Min-heap** | **O(log n)** | **O(1) peek / O(log n) remove** | Guaranteed bounds, array-based, no pointers, exactly the "serve the minimum" operation we need |

\*average case; O(n) worst case without balancing.

## 3. Data Structure

```
typedef struct { int id; char name[40]; int severity; long arrival; } Patient;
typedef struct { Patient data[50]; int size; long nextArrival; } Heap;
```

Array representation of a complete binary tree: for index `i`, parent = `(i-1)/2`, left = `2i+1`, right = `2i+2`.

```
Example after admitting severities 3,5,1,2,4,2:

            [103 | sev 1]                     array:
            /           \                     idx: 0    1    2    3    4    5
     [104 | 2]         [106 | 2]                   103  104  106  102  105  101
      /     \           /
 [102 | 5] [105 | 4] [101 | 3]
```

## 4. Operations and Complexity

| # | Menu option | Heap operation | Time complexity | Notes |
|---|---|---|---|---|
| 1 | Admit patient | insert + `siftUp` | O(n) for duplicate-ID check + O(log n) | rejects full heap, duplicate ID, bad input |
| 2 | Treat next | extract-min + `siftDown` | **O(log n)** | rejects empty heap |
| 3 | View next | peek | **O(1)** | |
| 4 | Change severity | find + decrease/increase-key | O(n) find + O(log n) | `siftUp` if more urgent, `siftDown` if less urgent |
| 5 | Remove patient | delete arbitrary | O(n) find + O(log n) | last element fills the hole, then sift up *or* down |
| 6 | Search by ID | linear scan | O(n) | also reports patients ahead in line |
| 7 | Waiting list (in order) | heap-sort on a **copy** | O(n log n) | original heap is not disturbed |
| 8 | Show heap array | traversal | O(n) | internal view, useful in viva |
| 9 | Severity summary | counting | O(n) | |

Space: O(n), fixed array of `MAX_PATIENTS = 50`.

> Possible improvement: keep a `pos[id]` index table (or hash table) so options 4, 5, 6 become O(log n)/O(1) lookup. We kept the linear search to keep the heap the single core structure; n ≤ 50 so it is cheap.

## 5. Edge Cases Handled

| Case | Behaviour |
|---|---|
| Heap **full** (50 patients) | Admission refused with message |
| Heap **empty** | Treat / peek / change / remove / search print "no patients waiting" |
| **Duplicate** patient ID | Rejected before any data is read further |
| ID **not found** | Clear message on change / remove / search |
| **Invalid input** (letters, blank, out of range, over-long or non-alphabetic name) | Re-prompts; the program never crashes or loops on bad input |
| **Ties** in severity | Resolved by arrival number (FCFS) |
| End-of-input (EOF / Ctrl-D) | Exits cleanly |

## 6. Build, Run, Test

```bash
make            # or: gcc -Wall -Wextra -o triage triage.c
./triage
make test       # randomized stress test: 800,000 random operations
```

The stress test (`tests/stress_test.c`) runs random admit / treat / change / remove operations and checks after every step that the heap property holds, and at the end that draining the heap returns patients in correct priority order.

## 7. Sample Run

Full output in [`docs/sample_run.txt`](docs/sample_run.txt). Excerpt (menu text trimmed):

```
Enter choice: 10
  Loaded 6 demo patients (duplicates/overflow skipped).
Enter choice: 7
  Rank ID     Name                   Severity         Arrival
  1    103    Suresh Babu            1 - Critical     #3
  2    104    Meena Iyer             2 - Emergency    #4
  3    106    Divya Nair             2 - Emergency    #6
  4    101    Ravi Kumar             3 - Urgent       #1
  5    105    Kiran Shetty           4 - Less urgent  #5
  6    102    Anita Rao              5 - Non-urgent   #2
Enter choice: 2
  >> Now treating: Suresh Babu (ID 103), severity 1 - Critical, arrival #3
     (the critical patient is served first although he arrived third)
Enter choice: 4   (ID 105, new severity 1)
  ~ Patient 105: severity 4 -> 1 (escalated).
```

> **TODO before submission:** add real screenshots of your own terminal run in `docs/screenshots/`.

## 8. Team

| Name | USN | Role |
|---|---|---|
| _Member 1_ | _1XXxxxxx_ | Heap core: insert, extract-min, sift operations |
| _Member 2_ | _1XXxxxxx_ | Change-severity / delete-arbitrary, search, edge cases |
| _Member 3_ | _1XXxxxxx_ | Menu & input validation, testing, README / PPT |

## 9. AI Usage

See [`AI_LOG.md`](AI_LOG.md).
