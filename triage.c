/*
 * Hospital Emergency Triage System
 * --------------------------------
 * Data structure : Binary min-heap (priority queue) stored in an array.
 * Language       : C (no STL / library containers for the core structure)
 *
 * Priority rule  : lower severity level = more urgent
 *                  1 = Critical, 2 = Emergency, 3 = Urgent, 4 = Less urgent, 5 = Non-urgent
 *                  Ties are broken by arrival number (first come, first served).
 *
 * Build : gcc -Wall -Wextra -o triage triage.c
 * Run   : ./triage
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PATIENTS 50     /* heap capacity -> "full" edge case */
#define NAME_LEN     40

/* ---------- Node stored in the heap array ---------- */
typedef struct {
    int  id;                /* unique patient ID (user supplied)      */
    char name[NAME_LEN];
    int  severity;          /* 1 (most urgent) .. 5 (least urgent)    */
    long arrival;           /* arrival sequence number (tie-breaker)  */
} Patient;

/* ---------- The min-heap ---------- */
typedef struct {
    Patient data[MAX_PATIENTS];
    int     size;
    long    nextArrival;    /* increases by 1 for every admission     */
} Heap;

static const char *SEVERITY_LABEL[6] = {
    "", "Critical", "Emergency", "Urgent", "Less urgent", "Non-urgent"
};

/* ===================================================================
 *  Core heap helpers
 * =================================================================== */

/* returns 1 if a must be served before b */
static int higherPriority(const Patient *a, const Patient *b) {
    if (a->severity != b->severity) return a->severity < b->severity;
    return a->arrival < b->arrival;
}

static void swapPatients(Patient *a, Patient *b) {
    Patient t = *a; *a = *b; *b = t;
}

static void heapInit(Heap *h) {
    h->size = 0;
    h->nextArrival = 1;
}

static int isEmpty(const Heap *h) { return h->size == 0; }
static int isFull (const Heap *h) { return h->size == MAX_PATIENTS; }

/* move element at index i up until heap property holds -- O(log n) */
static void siftUp(Heap *h, int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (higherPriority(&h->data[i], &h->data[parent])) {
            swapPatients(&h->data[i], &h->data[parent]);
            i = parent;
        } else break;
    }
}

/* move element at index i down until heap property holds -- O(log n) */
static void siftDown(Heap *h, int i) {
    for (;;) {
        int l = 2 * i + 1, r = 2 * i + 2, best = i;
        if (l < h->size && higherPriority(&h->data[l], &h->data[best])) best = l;
        if (r < h->size && higherPriority(&h->data[r], &h->data[best])) best = r;
        if (best == i) break;
        swapPatients(&h->data[i], &h->data[best]);
        i = best;
    }
}

/* linear search by patient ID; returns index or -1 -- O(n) */
static int findById(const Heap *h, int id) {
    for (int i = 0; i < h->size; i++)
        if (h->data[i].id == id) return i;
    return -1;
}

/* ===================================================================
 *  Heap operations
 * =================================================================== */

/* Admit a patient. Returns 0 ok, -1 full, -2 duplicate ID -- O(n) (dup check) + O(log n) */
static int admitPatient(Heap *h, int id, const char *name, int severity) {
    if (isFull(h)) return -1;
    if (findById(h, id) != -1) return -2;

    Patient p;
    p.id = id;
    strncpy(p.name, name, NAME_LEN - 1);
    p.name[NAME_LEN - 1] = '\0';
    p.severity = severity;
    p.arrival  = h->nextArrival++;

    h->data[h->size] = p;           /* place at the end ...            */
    siftUp(h, h->size);             /* ... then restore heap order     */
    h->size++;
    return 0;
}

/* Look at the most urgent patient without removing -- O(1). Returns 0/-1 */
static int peekNext(const Heap *h, Patient *out) {
    if (isEmpty(h)) return -1;
    *out = h->data[0];
    return 0;
}

/* Treat (remove) the most urgent patient -- O(log n). Returns 0/-1 */
static int treatNext(Heap *h, Patient *out) {
    if (isEmpty(h)) return -1;
    *out = h->data[0];
    h->size--;
    if (h->size > 0) {
        h->data[0] = h->data[h->size];   /* move last to root */
        siftDown(h, 0);
    }
    return 0;
}

/* Change a patient's severity (condition worsens / improves).
 * Returns 0 ok, -1 not found. -- O(n) find + O(log n) re-heapify */
static int changeSeverity(Heap *h, int id, int newSeverity, int *oldSeverity) {
    int i = findById(h, id);
    if (i == -1) return -1;
    *oldSeverity = h->data[i].severity;
    h->data[i].severity = newSeverity;
    if (newSeverity < *oldSeverity) siftUp(h, i);       /* more urgent  */
    else if (newSeverity > *oldSeverity) siftDown(h, i); /* less urgent  */
    return 0;
}

/* Remove an arbitrary patient (left without being seen). -- O(n) + O(log n)
 * Returns 0 ok, -1 not found */
static int removeById(Heap *h, int id, Patient *out) {
    int i = findById(h, id);
    if (i == -1) return -1;
    *out = h->data[i];
    h->size--;
    if (i != h->size) {
        h->data[i] = h->data[h->size];  /* fill hole with last element */
        siftUp(h, i);                   /* it may need to go up ...    */
        siftDown(h, i);                 /* ... or down (only one acts) */
    }
    return 0;
}

/* ===================================================================
 *  Display helpers
 * =================================================================== */

static void printRow(int rank, const Patient *p) {
    printf("  %-4d %-6d %-22s %d - %-12s #%ld\n",
           rank, p->id, p->name, p->severity, SEVERITY_LABEL[p->severity], p->arrival);
}

static void printHeader(void) {
    printf("  %-4s %-6s %-22s %-16s %s\n", "Rank", "ID", "Name", "Severity", "Arrival");
    printf("  ------------------------------------------------------------------\n");
}

/* Show the waiting queue in serving order WITHOUT disturbing the real heap.
 * Works on a copy: repeatedly extract-min from the copy -- O(n log n). */
static void displayQueue(const Heap *h) {
    if (isEmpty(h)) { printf("  The waiting room is empty.\n"); return; }
    Heap copy = *h;
    Patient p;
    int rank = 1;
    printHeader();
    while (treatNext(&copy, &p) == 0) printRow(rank++, &p);
    printf("  Total waiting: %d / %d\n", h->size, MAX_PATIENTS);
}

/* Show the raw array layout of the heap (for teaching / viva). */
static void displayHeapArray(const Heap *h) {
    if (isEmpty(h)) { printf("  Heap is empty.\n"); return; }
    printf("  index : [id|sev]  (parent index in brackets)\n");
    for (int i = 0; i < h->size; i++) {
        printf("  %2d : [%d|%d]", i, h->data[i].id, h->data[i].severity);
        if (i > 0) printf("  (parent %d)", (i - 1) / 2);
        else       printf("  (root)");
        printf("\n");
    }
}

/* Count patients per severity level -- O(n) */
static void displaySummary(const Heap *h) {
    int count[6] = {0};
    for (int i = 0; i < h->size; i++) count[h->data[i].severity]++;
    printf("  Severity summary:\n");
    for (int s = 1; s <= 5; s++)
        printf("    %d - %-12s : %d\n", s, SEVERITY_LABEL[s], count[s]);
}

/* ===================================================================
 *  Input helpers (robust against letters, empty lines, overflow)
 * =================================================================== */

static void trim(char *s) {
    size_t n = strlen(s);
    while (n > 0 && isspace((unsigned char)s[n - 1])) s[--n] = '\0';
    size_t start = 0;
    while (s[start] && isspace((unsigned char)s[start])) start++;
    if (start) memmove(s, s + start, strlen(s + start) + 1);
}

/* read an integer in [lo, hi]; keeps asking until valid. Returns 1 on success, 0 on EOF */
static int readInt(const char *prompt, int lo, int hi, int *out) {
    char buf[64];
    for (;;) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof buf, stdin)) return 0;
        trim(buf);
        char *end;
        long v = strtol(buf, &end, 10);
        if (buf[0] == '\0' || *end != '\0')
            printf("  ! Invalid input: please enter a whole number.\n");
        else if (v < lo || v > hi)
            printf("  ! Out of range: enter a value between %d and %d.\n", lo, hi);
        else { *out = (int)v; return 1; }
    }
}

/* read a non-empty name (letters, spaces, '.', '-' only) */
static int readName(const char *prompt, char *out) {
    char buf[128];
    for (;;) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof buf, stdin)) return 0;
        trim(buf);
        if (buf[0] == '\0') { printf("  ! Name cannot be empty.\n"); continue; }
        if (strlen(buf) >= NAME_LEN) { printf("  ! Name too long (max %d chars).\n", NAME_LEN - 1); continue; }
        int ok = 1;
        for (size_t i = 0; buf[i]; i++)
            if (!isalpha((unsigned char)buf[i]) && buf[i] != ' ' && buf[i] != '.' && buf[i] != '-') ok = 0;
        if (!ok) { printf("  ! Name may contain only letters, spaces, '.' and '-'.\n"); continue; }
        strcpy(out, buf);
        return 1;
    }
}

static void printSeverityGuide(void) {
    printf("  Severity: 1=Critical  2=Emergency  3=Urgent  4=Less urgent  5=Non-urgent\n");
}

/* ===================================================================
 *  Menu actions
 * =================================================================== */

static void actionAdmit(Heap *h) {
    if (isFull(h)) { printf("  ! Hospital at capacity (%d). Cannot admit more patients.\n", MAX_PATIENTS); return; }
    int id, sev; char name[NAME_LEN];
    if (!readInt("  Patient ID (1-99999): ", 1, 99999, &id)) return;
    if (findById(h, id) != -1) { printf("  ! Patient ID %d already exists.\n", id); return; }
    if (!readName("  Patient name: ", name)) return;
    printSeverityGuide();
    if (!readInt("  Severity (1-5): ", 1, 5, &sev)) return;
    if (admitPatient(h, id, name, sev) == 0)
        printf("  + Admitted %s (ID %d) as severity %d - %s.\n", name, id, sev, SEVERITY_LABEL[sev]);
}

static void actionTreat(Heap *h) {
    Patient p;
    if (treatNext(h, &p) == -1) { printf("  ! No patients waiting.\n"); return; }
    printf("  >> Now treating: %s (ID %d), severity %d - %s, arrival #%ld\n",
           p.name, p.id, p.severity, SEVERITY_LABEL[p.severity], p.arrival);
}

static void actionPeek(const Heap *h) {
    Patient p;
    if (peekNext(h, &p) == -1) { printf("  ! No patients waiting.\n"); return; }
    printf("  Next in line: %s (ID %d), severity %d - %s\n",
           p.name, p.id, p.severity, SEVERITY_LABEL[p.severity]);
}

static void actionChange(Heap *h) {
    if (isEmpty(h)) { printf("  ! No patients waiting.\n"); return; }
    int id, sev, old;
    if (!readInt("  Patient ID: ", 1, 99999, &id)) return;
    if (findById(h, id) == -1) { printf("  ! Patient ID %d not found.\n", id); return; }
    printSeverityGuide();
    if (!readInt("  New severity (1-5): ", 1, 5, &sev)) return;
    changeSeverity(h, id, sev, &old);
    if (sev == old) printf("  = Severity unchanged (%d).\n", sev);
    else printf("  ~ Patient %d: severity %d -> %d (%s).\n", id, old, sev, sev < old ? "escalated" : "downgraded");
}

static void actionRemove(Heap *h) {
    if (isEmpty(h)) { printf("  ! No patients waiting.\n"); return; }
    int id; Patient p;
    if (!readInt("  Patient ID to remove: ", 1, 99999, &id)) return;
    if (removeById(h, id, &p) == -1) { printf("  ! Patient ID %d not found.\n", id); return; }
    printf("  - Removed %s (ID %d) from the queue.\n", p.name, p.id);
}

static void actionSearch(const Heap *h) {
    if (isEmpty(h)) { printf("  ! No patients waiting.\n"); return; }
    int id;
    if (!readInt("  Patient ID to search: ", 1, 99999, &id)) return;
    int i = findById(h, id);
    if (i == -1) { printf("  ! Patient ID %d not found.\n", id); return; }
    /* position in serving order = number of patients with higher priority + 1 */
    int ahead = 0;
    for (int k = 0; k < h->size; k++)
        if (higherPriority(&h->data[k], &h->data[i])) ahead++;
    printf("  Found: %s (ID %d), severity %d - %s. Patients ahead: %d\n",
           h->data[i].name, id, h->data[i].severity, SEVERITY_LABEL[h->data[i].severity], ahead);
}

static void loadDemo(Heap *h) {
    struct { int id; const char *name; int sev; } demo[] = {
        {101, "Ravi Kumar", 3}, {102, "Anita Rao", 5}, {103, "Suresh Babu", 1},
        {104, "Meena Iyer", 2}, {105, "Kiran Shetty", 4}, {106, "Divya Nair", 2}
    };
    int added = 0;
    for (int i = 0; i < 6; i++)
        if (admitPatient(h, demo[i].id, demo[i].name, demo[i].sev) == 0) added++;
    printf("  Loaded %d demo patients (duplicates/overflow skipped).\n", added);
}

static void printMenu(void) {
    printf("\n=========== EMERGENCY TRIAGE (min-heap) ===========\n");
    printf("  1. Admit new patient            [insert]\n");
    printf("  2. Treat next patient           [extract-min]\n");
    printf("  3. View next patient            [peek]\n");
    printf("  4. Change patient severity      [decrease/increase key]\n");
    printf("  5. Remove patient (left)        [delete arbitrary]\n");
    printf("  6. Search patient by ID\n");
    printf("  7. Show waiting list (serving order)\n");
    printf("  8. Show heap array (internal view)\n");
    printf("  9. Severity summary\n");
    printf("  10. Load demo data\n");
    printf("  0. Exit\n");
    printf("===================================================\n");
}

int main(void) {
    Heap hospital;
    heapInit(&hospital);
    int choice;

    for (;;) {
        printMenu();
        if (!readInt("Enter choice: ", 0, 10, &choice)) break;
        printf("\n");
        switch (choice) {
            case 1:  actionAdmit(&hospital);          break;
            case 2:  actionTreat(&hospital);          break;
            case 3:  actionPeek(&hospital);           break;
            case 4:  actionChange(&hospital);         break;
            case 5:  actionRemove(&hospital);         break;
            case 6:  actionSearch(&hospital);         break;
            case 7:  displayQueue(&hospital);         break;
            case 8:  displayHeapArray(&hospital);     break;
            case 9:  displaySummary(&hospital);       break;
            case 10: loadDemo(&hospital);             break;
            case 0:  printf("  Goodbye. %d patient(s) still waiting.\n", hospital.size); return 0;
        }
    }
    return 0;
}
