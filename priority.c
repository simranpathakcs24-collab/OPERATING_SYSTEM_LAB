#include <stdio.h>

#include <stdbool.h>

struct Process {
    int pid;
    int at;
    int bt;
    int rem;
    int pri;
    int ct;
    int tat;
    int wt;
    int rt;
    bool is_completed;
    int ft;
};

void calculateTimes(struct Process p[], int n) {
    for (int i = 0; i < n; i++) {
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
        p[i].rt = p[i].ft - p[i].at;
        
    }
}

void printTable(struct Process p[], int n) {
    float tatavg=0, wtavg=0, rtavg=0;
    printf("\nPID\tAT\tBT\tPRI\tCT\tTAT\tWT\tRT\n");
    for (int i = 0; i < n; i++) {
        tatavg+=p[i].tat;
        wtavg+=p[i].wt;
         rtavg+=p[i].rt;
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n", 
               p[i].pid, p[i].at, p[i].bt, p[i].pri,
               p[i].ct, p[i].tat, p[i].wt, p[i].rt);
    }
printf("TAT average= %.2f\nWT average= %.2f\nRT average= %.2f",tatavg/n,wtavg/n,rtavg/n);
    
}

void priNonPreemptive(struct Process p[], int n) {
    int current_time = 0, completed = 0;
    while (completed != n) {
        int idx = -1;
        int max_pri = 9999;
        for (int i = 0; i < n; i++) {
            if (p[i].at <= current_time && !p[i].is_completed) {
                if (p[i].pri < max_pri) {
                    max_pri = p[i].pri;
                    idx = i;
                }
                if (p[i].pri == max_pri) {
                    if (p[i].at < p[idx].at) idx = i;
                }
            }
        }
        if (idx != -1) {
            p[idx].ft = current_time;
            p[idx].ct = current_time + p[idx].bt;
            p[idx].is_completed = true;
            current_time = p[idx].ct;
            completed++;
        } else {
            current_time++;
        }
    }
    calculateTimes(p, n);
     printTable(p,n);
}

void priPreemptive(struct Process p[], int n) {
    int current_time = 0, completed = 0;
    for (int i = 0; i < n; i++) p[i].rem = p[i].bt;

    while (completed != n) {
        int idx = -1;
        int max_pri = 9999;
        for (int i = 0; i < n; i++) {
            if (p[i].at <= current_time && !p[i].is_completed && p[i].rem > 0) {
                if (p[i].pri < max_pri) {
                    max_pri = p[i].pri;
                    idx = i;
                }
                if (p[i].pri == max_pri) {
                    if (p[i].at < p[idx].at) idx = i;
                }
            }
        }
        if (idx != -1) {
            if (p[idx].rem == p[idx].bt) p[idx].ft = current_time;
            p[idx].rem--;
            current_time++;
            if (p[idx].rem == 0) {
                p[idx].ct = current_time;
                p[idx].is_completed = true;
                completed++;
            }
        } else {
            current_time++;
        }
    }
    calculateTimes(p, n);
     printTable(p,n);
}
int main() {
    int n, choice;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    struct Process p[n], o[n];
    for (int i = 0; i < n; i++) {
        printf("enter process id: ");
        scanf("%d",&p[i].pid);
        printf("enter arrival time, burst time and priority: ");
        scanf("%d%d%d", &p[i].at,&p[i].bt, &p[i].pri);
        p[i].is_completed = false;
        o[i] = p[i]; 
    }
printf("priority scheduling ( non preemptive) \n");
priNonPreemptive(o, n); 
printf("\npriority scheduling( preemptive) \n");
priPreemptive(p, n); 
    return 0;
}