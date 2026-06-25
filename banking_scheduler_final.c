#include <stdio.h>
#include <string.h>
#define MAX 20
// ─────────────────────────────────────────────
//  Transaction structure
// ─────────────────────────────────────────────
struct Transaction {
    int  id;
    char name[40];   // transaction name
    int  arrival;
    int  burst;
    int  priority;   // lower = higher priority
    int  completion;
    int  turnaround;
    int  waiting;
    int  remaining;  // for Round Robin
    int  visited;    // for SJF / Priority
};
// ─────────────────────────────────────────────
//  Helper: print separator line
// ─────────────────────────────────────────────
void printLine(int cols) {
    for (int i = 0; i < cols; i++) printf("-");
    printf("\n");
}
// ─────────────────────────────────────────────
//  Helper: print averages
// ─────────────────────────────────────────────
void printAvg(struct Transaction p[], int n) {
    float awt = 0, atat = 0;
    for (int i = 0; i < n; i++) {
        awt  += p[i].waiting;
        atat += p[i].turnaround;
    }
    printf("Average Waiting Time    = %.2f ms\n", awt  / n);
    printf("Average Turnaround Time = %.2f ms\n", atat / n);
}
// ─────────────────────────────────────────────
//  1. FCFS
// ─────────────────────────────────────────────
void fcfs(struct Transaction p[], int n) {
    // sort by arrival time (simple bubble sort)
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (p[j].arrival > p[j+1].arrival) {
                struct Transaction tmp = p[j];
                p[j] = p[j+1];
                p[j+1] = tmp;
            }
    int time = 0;
    for (int i = 0; i < n; i++) {
        if (time < p[i].arrival)
            time = p[i].arrival;
        time            += p[i].burst;
        p[i].completion  = time;
        p[i].turnaround  = p[i].completion - p[i].arrival;
        p[i].waiting     = p[i].turnaround - p[i].burst;
    }
printf("\n%-5s %-22s %6s %6s %6s %6s %6s\n",
           "ID", "Transaction", "AT", "BT", "CT", "TAT", "WT");
    printLine(65);
    for (int i = 0; i < n; i++)
        printf("%-5d %-22s %6d %6d %6d %6d %6d\n",
               p[i].id, p[i].name,
               p[i].arrival, p[i].burst,
               p[i].completion, p[i].turnaround, p[i].waiting);
    printLine(65);
    printAvg(p, n);
}
// ─────────────────────────────────────────────
//  2. SJF (Non-Preemptive)
// ─────────────────────────────────────────────
void sjf(struct Transaction p[], int n) {
    for (int i = 0; i < n; i++) p[i].visited = 0;
    int time = 0, completed = 0;
    while (completed < n) {
        int idx = -1, minBurst = 99999;
        for (int i = 0; i < n; i++)
            if (!p[i].visited && p[i].arrival <= time && p[i].burst < minBurst) {
                minBurst = p[i].burst;
                idx = i;
            }
        if (idx == -1) { time++; continue; }
        time             += p[idx].burst;
        p[idx].completion = time;
        p[idx].turnaround = p[idx].completion - p[idx].arrival;
        p[idx].waiting    = p[idx].turnaround  - p[idx].burst;
        p[idx].visited    = 1;
        completed++;
    }
    printf("\n%-5s %-22s %6s %6s %6s %6s %6s\n",
           "ID", "Transaction", "AT", "BT", "CT", "TAT", "WT");
    printLine(65);
    for (int i = 0; i < n; i++)
        printf("%-5d %-22s %6d %6d %6d %6d %6d\n",
               p[i].id, p[i].name,
               p[i].arrival, p[i].burst,
               p[i].completion, p[i].turnaround, p[i].waiting);
    printLine(65);
    printAvg(p, n);
}
// ─────────────────────────────────────────────
//  3. Round Robin
// ─────────────────────────────────────────────
void roundRobin(struct Transaction p[], int n, int tq) {
    for (int i = 0; i < n; i++) p[i].remaining = p[i].burst;
    // sort by arrival
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (p[j].arrival > p[j+1].arrival) {
                struct Transaction tmp = p[j];
                p[j] = p[j+1];
                p[j+1] = tmp;
            }
    int time = 0, completed = 0;
 while (completed < n) {
        int did_work = 0;
        for (int i = 0; i < n; i++) {
            if (p[i].remaining > 0 && p[i].arrival <= time) {
                did_work = 1;
                if (p[i].remaining > tq) {
                    time           += tq;
                    p[i].remaining -= tq;
                } else {
                    time            += p[i].remaining;
                    p[i].completion  = time;
                    p[i].turnaround  = p[i].completion - p[i].arrival;
                    p[i].waiting     = p[i].turnaround  - p[i].burst;
                    p[i].remaining   = 0;
                    completed++;
                }
            }
        }
        if (!did_work) time++;
    }
    printf("\n%-5s %-22s %6s %6s %6s %6s %6s\n",
           "ID", "Transaction", "AT", "BT", "CT", "TAT", "WT");
    printLine(65);
    for (int i = 0; i < n; i++)
        printf("%-5d %-22s %6d %6d %6d %6d %6d\n",
               p[i].id, p[i].name,
               p[i].arrival, p[i].burst,
               p[i].completion, p[i].turnaround, p[i].waiting);
    printLine(65);
    printAvg(p, n);
}
// ─────────────────────────────────────────────
//  4. Priority Scheduling (Non-Preemptive)
// ─────────────────────────────────────────────
void priorityScheduling(struct Transaction p[], int n) {
    for (int i = 0; i < n; i++) p[i].visited = 0;
    int time = 0, completed = 0;
    while (completed < n) {
        int idx = -1, highestPri = 99999;
        for (int i = 0; i < n; i++)
            if (!p[i].visited && p[i].arrival <= time && p[i].priority < highestPri) {
                highestPri = p[i].priority;
                idx = i;
            }
        if (idx == -1) { time++; continue; }
        time             += p[idx].burst;
        p[idx].completion = time;
        p[idx].turnaround = p[idx].completion - p[idx].arrival;
        p[idx].waiting    = p[idx].turnaround  - p[idx].burst;
        p[idx].visited    = 1;
        completed++;
    }
    printf("\n%-5s %-22s %6s %6s %4s %6s %6s %6s\n",
           "ID", "Transaction", "AT", "BT", "PRI", "CT", "TAT", "WT");
    printLine(70);
    for (int i = 0; i < n; i++)
        printf("%-5d %-22s %6d %6d %4d %6d %6d %6d\n",
               p[i].id, p[i].name,
               p[i].arrival, p[i].burst, p[i].priority,
p[i].completion, p[i].turnaround, p[i].waiting);
    printLine(70);
    printAvg(p, n);
}
// ─────────────────────────────────────────────
//  Comparison Report
// ─────────────────────────────────────────────
void comparisonReport(float awt[], float atat[], char *labels[], int count) {
    printf("\n");
    printLine(60);
    printf("           COMPARISON REPORT\n");
    printLine(60);
    printf("%-20s %15s %15s\n", "Algorithm", "Avg Wait (ms)", "Avg TAT (ms)");
    printLine(60);
    for (int i = 0; i < count; i++)
        printf("%-20s %15.2f %15.2f\n", labels[i], awt[i], atat[i]);
    printLine(60);
    // find best
    int bwt = 0, btat = 0;
    for (int i = 1; i < count; i++) {
        if (awt[i]  < awt[bwt])   bwt  = i;
        if (atat[i] < atat[btat]) btat = i;
    }
    printf("\nBest Avg Waiting Time    : %s (%.2f ms)\n", labels[bwt],  awt[bwt]);
    printf("Best Avg Turnaround Time : %s (%.2f ms)\n", labels[btat], atat[btat]);
    printLine(60);
    printf("\nEFFICIENCY & FAIRNESS ANALYSIS\n");
    printLine(60);
    printf("FCFS       : Simple, no starvation. Convoy effect with long txns.\n");
    printf("SJF        : Optimal avg wait. May starve long transactions.\n");
    printf("Round Robin: Most fair. Good for ATM & balance inquiries.\n");
    printf("Priority   : Critical transfers first. Low-priority may starve.\n");
    printLine(60);
    printf("\nRECOMMENDATION: Use Priority Scheduling for urgent transfers\n");
    printf("and Round Robin for routine banking operations.\n");
    printLine(60);
}
// ─────────────────────────────────────────────
//  Input helper
// ─────────────────────────────────────────────
void inputTransactions(struct Transaction p[], int n) {
    printf("\nTransaction Types:\n");
    printf("  1. ATM Withdrawal\n");
    printf("  2. Online Transfer\n");
    printf("  3. Balance Inquiry\n\n");
    char *types[] = {"ATM Withdrawal","Online Transfer","Balance Inquiry"};
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("--- Transaction T%d ---\n", i + 1);
        int choice = 0;
        printf("Type (1-3): ");
        scanf("%d", &choice);
        while (choice < 1 || choice > 3) {
            printf("Invalid input. Please enter 1, 2, or 3: ");
            scanf("%d", &choice);
        }
        strcpy(p[i].name, types[choice - 1]);
 printf("Arrival Time (ms): ");
        scanf("%d", &p[i].arrival);
        printf("Burst Time  (ms): ");
        scanf("%d", &p[i].burst);
        printf("Priority (1=highest): ");
        scanf("%d", &p[i].priority);
        p[i].visited   = 0;
        p[i].remaining = p[i].burst;
        printf("\n");
    }
}
// ─────────────────────────────────────────────
//  Copy array helper
// ─────────────────────────────────────────────
void copyArr(struct Transaction src[], struct Transaction dst[], int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}
// ─────────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────────
int main() {
    int n, tq;
    printf("==========================================\n");
    printf("   BANKING TRANSACTION PROCESSING SYSTEM  \n");
    printf("==========================================\n");
    printf("\nEnter number of transactions: ");
    scanf("%d", &n);
    if (n < 1 || n > MAX) {
        printf("Invalid count. Must be 1-%d.\n", MAX);
        return 1;
    }
    struct Transaction original[MAX];
    inputTransactions(original, n);
    printf("\nEnter Round Robin Time Quantum (ms): ");
    scanf("%d", &tq);
    // arrays to hold results of each algo
    struct Transaction p1[MAX], p2[MAX], p3[MAX], p4[MAX];
    float awt[4], atat[4];
    // ── FCFS ──────────────────────────────────
    copyArr(original, p1, n);
    printf("\n==========================================\n");
    printf("  1. FCFS — First Come First Served\n");
    printf("==========================================");
    fcfs(p1, n);
    {float s=0,t=0; for(int i=0;i<n;i++){s+=p1[i].waiting;t+=p1[i].turnaround;}
     awt[0]=s/n; atat[0]=t/n;}
    // ── SJF ───────────────────────────────────
    copyArr(original, p2, n);
    printf("\n==========================================\n");
    printf("  2. SJF — Shortest Job First\n");
    printf("==========================================");
 sjf(p2, n);
    {float s=0,t=0; for(int i=0;i<n;i++){s+=p2[i].waiting;t+=p2[i].turnaround;}
     awt[1]=s/n; atat[1]=t/n;}
    // ── Round Robin ───────────────────────────
    copyArr(original, p3, n);
    printf("\n==========================================\n");
    printf("  3. Round Robin (Quantum = %d ms)\n", tq);
    printf("==========================================");
    roundRobin(p3, n, tq);
    {float s=0,t=0; for(int i=0;i<n;i++){s+=p3[i].waiting;t+=p3[i].turnaround;}
     awt[2]=s/n; atat[2]=t/n;}
    // ── Priority ──────────────────────────────
    copyArr(original, p4, n);
    printf("\n==========================================\n");
    printf("  4. Priority Scheduling\n");
    printf("==========================================");
    priorityScheduling(p4, n);
    {float s=0,t=0; for(int i=0;i<n;i++){s+=p4[i].waiting;t+=p4[i].turnaround;}
     awt[3]=s/n; atat[3]=t/n;}
    // ── Comparison Report ─────────────────────
    char *labels[] = {"FCFS", "SJF", "Round Robin", "Priority"};
    comparisonReport(awt, atat, labels, 4);
    return 0;
}
