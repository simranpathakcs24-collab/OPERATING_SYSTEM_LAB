#include <stdio.h>
typedef struct
{
    int id;
    int arrival;
    int burst;
    int period;
    int deadline;
    int rem;
    int abs_deadline;
} Task;
int gantt[100];
void edf(Task tasks[], int n, int sim_limit)
{

    int current_task = -1;

    for (int t = 0; t < sim_limit; t++)
    {

        for (int i = 0; i < n; i++)
        {
            if (t > tasks[i].arrival && (t - tasks[i].arrival) % tasks[i].period == 0)
            {
                tasks[i].rem = tasks[i].burst;
                tasks[i].abs_deadline = t + tasks[i].deadline;
            }
        }
        int best_idx = -1;
        int min_deadline = 1e9;
        if (current_task != -1 && tasks[current_task].rem > 0 && t >= tasks[current_task].arrival)
        {
            best_idx = current_task;
            min_deadline = tasks[best_idx].abs_deadline;
        }

        for (int i = 0; i < n; i++)
        {
            if (t >= tasks[i].arrival && tasks[i].rem > 0)
            {
                if (tasks[i].abs_deadline < min_deadline)
                {
                    min_deadline = tasks[i].abs_deadline;
                    best_idx = i;
                }
            }
        }

        if (best_idx != -1)
        {
            gantt[t] = tasks[best_idx].id;
            tasks[best_idx].rem--;
            current_task = best_idx;
            // printf("%2d   | Task %d\n", t, tasks[best_idx].id);
            if (t + 1 > tasks[best_idx].abs_deadline && tasks[best_idx].rem > 0)
            {
                printf("!!! DEADLINE MISS: Task %d at Time %d !!!\n", tasks[best_idx].id, t + 1);
            }
        }
        else
        {
            gantt[t] = 0;
            current_task = -1;
            // printf("%2d   | Idle\n", t);
        }
    }
}
void ganttchart(int sim_limit)
{
    printf("\n--- Gantt Chart ---\n|");
    for (int t = 0; t < sim_limit; t++)
    {
        if (gantt[t] == 0)
            printf(" I|");
        else
            printf("P%d|", gantt[t]);
    }
    printf("\n0");
    for (int t = 1; t <= sim_limit; t++)
        printf("%3d", t);
    printf("\n");
}
int main()
{
    int n, sim_limit;
    float cpu_utilization = 0.0;
    printf("Enter number of tasks: ");
    scanf("%d", &n);
    printf("Enter simulation time limit: ");
    scanf("%d", &sim_limit);
    Task tasks[n];
    for (int i = 0; i < n; i++)
    {
        printf("\nenterprocess id, Arrival, Burst, Period, Deadline: ");
        scanf("%d%d%d%d%d", &tasks[i].id, &tasks[i].arrival, &tasks[i].burst, &tasks[i].period, &tasks[i].deadline);
        tasks[i].rem = tasks[i].burst;
        tasks[i].abs_deadline = tasks[i].arrival + tasks[i].deadline;
        cpu_utilization += (float)tasks[i].burst / (float)tasks[i].period;
    }
    if (cpu_utilization <= 1.0)
    {
        printf("\nCPU Utilization: %.2f%% - Schedulable\n", cpu_utilization * 100);
        edf(tasks, n, sim_limit);
        ganttchart(sim_limit);
    }
    else
    {
        printf("\nCPU Utilization: %.2f%% - Not Schedulable\n", cpu_utilization * 100);
    }

    return 0;
}