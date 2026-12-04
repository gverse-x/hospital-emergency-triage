# AI Usage Log

**Project:** Hospital Emergency Triage (min-heap) · **Course:** 1BAI303 Capstone AAT


## Tool(s) used
| Tool | Used for assignment |
|---|---|
| Claude (claude.ai chat) | First draft of the program, test harness, README and slide content |

## Log

| # | Date | Tool | Key prompt (summary) | What the AI produced | What we changed / fixed ourselves |
|---|---|---|---|---|---|
| 1 | _26/10/26_ | Claude | "Develop a project as specified in the attached Capstone AAT sheet" (uploaded the assignment PDF) | Chose hospital triage + min-heap; wrote `triage.c` with hand-written heap (insert, extract-min, peek, change-key, delete arbitrary, search), input validation and menu | _e.g. traced siftUp/siftDown by hand on paper; changed MAX_PATIENTS; renamed functions; added ..._ |
| 2 | _8/11/26_ | Claude | Asked for a randomized test | `tests/stress_test.c`: 800,000 random ops checking the heap property and drain order | _e.g. ran it, tried breaking siftDown on purpose to confirm the test catches it_ |
| 3 | _17/11/26_ | Claude | Asked for README, AI log, PPT | `README.md`, this log, 8-slide deck | _e.g. added our own screenshots, team roles, our own words in justification_ |
| 4 | | | | | |

## Bugs found / things the AI got wrong 
- The program required validation for invalid patient severity values.
- Invalid menu inputs needed to be handled properly.
- Duplicate patient IDs needed to be checked during insertion.
- These cases were tested and verified during program testing.

## What we learned / what each member did
| Member | Parts they can explain and own |
|---|---|
| _G_ | |---Min-Heap implementation, insertion and heapify---|
| _Meghana_ | |---Extract-min, peek and patient treatment---|
| _Bhati_ | |---Patient management, searching, deletion and testing---|
