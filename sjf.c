#include <stdio.h>

#include <stdbool.h>

struct Process {
    int pid;
    int at;
    int bt;
    int rem;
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
    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\tRT\n");
    for (int i = 0; i < n; i++) {
        tatavg+=p[i].tat;
        wtavg+=p[i].wt;
         rtavg+=p[i].rt;
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n", 
               p[i].pid, p[i].at, p[i].bt,p[i].ct, p[i].tat, p[i].wt, p[i].rt);
    }
printf("TAT average= %.2f\nWT average= %.2f\nRT average= %.2f",tatavg/n,wtavg/n,rtavg/n);
    
}
void sjfNonPreemptive(struct Process p[], int n) {
    int current_time = 0, completed = 0;
    while (completed != n) {
        int idx = -1;
        int min_bt = 9999;
        for (int i = 0; i < n; i++) {
            if (p[i].at <= current_time && !p[i].is_completed) {
                if (p[i].bt < min_bt) {
                    min_bt = p[i].bt;
                    idx = i;
                }
                if (p[i].bt == min_bt) {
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
void sjfPreemptive(struct Process p[], int n) {
    int current_time = 0, completed = 0;
    for (int i = 0; i < n; i++) p[i].rem = p[i].bt;

    while (completed != n) {
        int idx = -1;
        int min_rt = 9999;
        for (int i = 0; i < n; i++) {
            if (p[i].at <= current_time && !p[i].is_completed && p[i].rem > 0) {
                if (p[i].rem < min_rt) {
                    min_rt = p[i].rem;
                    idx = i;
                }
                if (p[i].rem == min_rt) {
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
        printf("enter arrival time and burst time ");
        scanf("%d%d", &p[i].at,&p[i].bt);
        p[i].is_completed = false;
        o[i] = p[i];
    }


printf("sjf( non preemptive) \n");
         sjfNonPreemptive(o, n); 
printf("\nsjf( preemptive) \n");
         sjfPreemptive(p, n); 
    return 0;
    }