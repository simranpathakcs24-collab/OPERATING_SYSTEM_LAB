#include <stdio.h>
struct Process
{
    int pid, at, bt, ft, ct, tat, wt, rt, type;
};
struct Process p[20], systemq[20], userq[20];
int gantt_pid[100];
int gantt_time[100];
int g_idx = 0;
void sort(struct Process p[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (p[j].at > p[j + 1].at)
            {
                struct Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}
void calculatetime(int scount, int ucount)
{
    sort(systemq, scount);
    sort(userq, ucount);
    int time = 0;
    for (int i = 0; i < scount; i++)
    {
        if (time < systemq[i].at)
        {
            time = systemq[i].at;
        }
        systemq[i].ft = time;
        systemq[i].rt = systemq[i].ft - systemq[i].at;
        time += systemq[i].bt;
        gantt_pid[g_idx] = systemq[i].pid;
        gantt_time[g_idx++] = time;
        systemq[i].ct = time;
        systemq[i].tat = systemq[i].ct - systemq[i].at;
        systemq[i].wt = systemq[i].tat - systemq[i].bt;
    }

    for (int i = 0; i < ucount; i++)
    {
        if (time < userq[i].at)
        {
            time = userq[i].at;
        }
        userq[i].ft = time;
        userq[i].rt = userq[i].ft - userq[i].at;
        time += userq[i].bt;
        gantt_pid[g_idx] = userq[i].pid;
        gantt_time[g_idx++] = time;
        userq[i].ct = time;
        userq[i].tat = userq[i].ct - userq[i].at;
        userq[i].wt = userq[i].tat - userq[i].bt;
    }
}
void display(struct Process q[], int count)
{
    float avgtat = 0, avgwt = 0, avgrt = 0;
    printf("\nTYPE\tPID\tAT\tBT\tFT\tCT\tTAT\tWT\tRT\n");
    for (int i = 0; i < count; i++)
    {
        printf("user\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n", q[i].pid, q[i].at, q[i].bt, q[i].ft, q[i].ct, q[i].tat, q[i].wt, q[i].rt);
        avgtat += q[i].tat;
        avgwt += q[i].wt;
        avgrt += q[i].rt;
    }
    printf("TAT average= %.2f\nWt avrage= %.2f\nRT average= %.2f\n", avgtat / count, avgwt / count, avgrt / count);
}
void printGantt(int n_steps)
{
    printf("\nGantt Chart:\n ");
    printf("\n|");
    for (int i = 0; i < n_steps; i++)
        printf("\tP%d\t|", gantt_pid[i]);
    printf("\n ");
    printf("\n%d\t", systemq[0].at); // Starting time
    for (int i = 0; i < n_steps; i++)
        printf("\t%d\t", gantt_time[i]);
    printf("\n");
}
int main()
{
    int n, scount = 0, ucount = 0;
    printf("enter number of processes: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++)
    {
        printf("enter process id, arrival time, burst time and type(sys=0,user=1): ");
        scanf("%d%d%d%d", &p[i].pid, &p[i].at, &p[i].bt, &p[i].type);
        if (p[i].type == 0)
            systemq[scount++] = p[i];
        else
            userq[ucount++] = p[i];
    }
    calculatetime(scount, ucount);
    display(systemq, scount);
    display(userq, ucount);
    printGantt(g_idx);
    return 0;
}