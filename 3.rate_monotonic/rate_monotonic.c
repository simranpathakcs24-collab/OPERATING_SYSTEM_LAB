#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
int timeline[100];
typedef struct processes {
    int id;
    int period;
    int execution;
    int remaining;
    int next_release;
    bool executed_once;
} Task;
void sortTasks(Task tasks[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (tasks[j].period > tasks[j + 1].period) {
                Task temp = tasks[j];
                tasks[j] = tasks[j + 1];
                tasks[j + 1] = temp;
            }
        }
    }
}
int findHighestPriorityReadyTask(Task tasks[], int n, int current_time) {
    int highest_priority_task_index = -1;
    for (int i = 0; i < n; i++) {
        if (tasks[i].next_release <= current_time && tasks[i].remaining > 0) {
            highest_priority_task_index = i;
            break;
        }
    }
    return highest_priority_task_index;
}
void rateMonotonicScheduler(Task tasks[], int n, int simulationtime) {
    sortTasks(tasks, n);
    printf("\nSimulation Start (Time 0 to %d)\n", simulationtime);
    for (int current_time = 0; current_time <= simulationtime; current_time++) {
        for (int i = 0; i < n; i++) {
            if (current_time % tasks[i].period == 0) {
                if (current_time > 0 && tasks[i].remaining > 0) {
                    printf("!!!Time %d: DEADLINE MISS: Task P%d failed to finish !!!\n", current_time,tasks[i].id);
                }
                tasks[i].remaining = tasks[i].execution;
                tasks[i].next_release = current_time;
            }
        }
        int current_task_index = -1;
        for (int i = 0; i < n; i++) {
            if (tasks[i].remaining > 0) {
                current_task_index = i;
                break;
            }
        }
        printf("Time %d ", current_time);
        if (current_task_index != -1) {
            timeline[current_time] = tasks[current_task_index].id;
            tasks[current_task_index].remaining--;
            printf("Task P%d\n", tasks[current_task_index].id);


            if (tasks[current_task_index].remaining == 0) {
                printf("Time %d Task P%d completed ,next release at T=%d.\n", current_time , tasks[current_task_index].id,tasks[current_task_index].next_release+tasks[current_task_index].period);
            }
        } else {
            timeline[current_time] = -1;
            printf("-%d CPU is idle.\n",current_time+1);
        }
    }
    printf("Simulation End\n");

}
void drawGanttChart(int timeline[], int max_time) {
    printf("\n--- Gantt Chart ---\n");
    printf("\n");
    for (int i = 0; i < max_time; i++) {
        if (timeline[i] == -1)
             printf("|\tID\t"); // Idle
        else printf("|\tP%d\t", timeline[i]);
    }
    printf("|\n");
    printf("0\t");
    for (int i = 1; i <= max_time; i++) printf("\t%d\t", i);
    printf("\n");
}
int main() {
   int n,simulationtime;
   printf("enter number of processes: ");
   scanf("%d",&n);
    Task myTasks[n];
   printf("enter simulation time: ");
   scanf("%d",&simulationtime);
    for (int i = 0; i < n; i++) {
        printf("enter process id, execution time, time period: ");
        scanf("%d%d%d",&myTasks[i].id,&myTasks[i].execution,&myTasks[i].period);
        myTasks[i].remaining = myTasks[i].execution;
        myTasks[i].next_release = 0;
    }
    rateMonotonicScheduler(myTasks, n,simulationtime);

    drawGanttChart(timeline, simulationtime);
    return 0;
}
