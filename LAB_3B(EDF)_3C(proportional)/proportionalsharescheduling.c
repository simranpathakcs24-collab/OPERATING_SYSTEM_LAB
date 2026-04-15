#include <stdio.h>
#include <stdbool.h>
typedef struct {
    int pid;
    float weight;
    float burst_time;
    float remaining_time;
    bool is_completed;
} Process;
typedef struct {
    int pid;
    float duration;
} GanttStep;

void draw_gantt_chart(GanttStep steps[], int step_count) {
    printf("\n--- GANTT CHART ---\n ");
    printf("\n|");

    for (int i = 0; i < step_count; i++) {
        printf("P%d\t|", steps[i].pid);
    }
    printf("\n");
  
    printf("|0.0\t");

    float current_time = 0;
    for (int i = 0; i < step_count; i++) {
        current_time += steps[i].duration;
        printf("%.1f\t", current_time);
    }
    printf("\n");
}

void proportional_share_scheduler(Process proc[], int n, float base_quantum) {
    float total_weight = 0;
    int completed_count = 0;
    GanttStep steps[100];
    int step_count = 0;

    for (int i = 0; i < n; i++) {
        total_weight += proc[i].weight;
        proc[i].remaining_time = proc[i].burst_time;
        proc[i].is_completed = false;
    }

    while (completed_count < n) {
        for (int i = 0; i < n; i++) {
            if (!proc[i].is_completed) {
                float time_slice = (proc[i].weight / total_weight) * base_quantum;
                float run_time = (proc[i].remaining_time <= time_slice) ? proc[i].remaining_time : time_slice;

                steps[step_count].pid= proc[i].pid;
                steps[step_count].duration = run_time;
                step_count++;

                proc[i].remaining_time -= run_time;
                if (proc[i].remaining_time <= 0) {
                    proc[i].is_completed = true;
                    completed_count++;
                    total_weight -= proc[i].weight;
                }
            }
        }
    }

    draw_gantt_chart(steps, step_count);
}

int main() {
   int n;
   float timequantum;   
    printf("Enter number of processes: ");
    scanf("%d", &n);
    Process p[n];
printf("Enter time quantum: ");
    scanf("%f", &timequantum);
    for (int i = 0; i < n; i++) {
        printf("enter process id: ");
        scanf("%d",&p[i].pid);
        printf("enter weight and burst time ");
        scanf("%f%f", &p[i].weight, &p[i].burst_time);
        p[i].is_completed = false;
    }

    proportional_share_scheduler(p, n, timequantum);

    return 0;
}