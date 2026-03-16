#include <stdio.h>
#include <stdbool.h>
struct Process
{
    int pid, at, bt, ft, ct, tat, wt, rt, remt;
};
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
void roundRobin(struct Process p[], int n, int quantum)
{
    int currenttime = 0, completed = 0, idx;
    int queue[100], front = 0, rear = 0;
    bool visited[100] = {false};
    sort(p, n);
    queue[rear++] = 0;
    visited[0] = true;
    while (completed < n)
    {
        idx = queue[front++];
        if (p[idx].at > currenttime)
        { 
            currenttime = p[idx].at;
        }
        if (p[idx].ft == -1)
        {
            p[idx].ft = currenttime;
            p[idx].rt = p[idx].ft - p[idx].at;
        }
        int execute = (p[idx].remt < quantum) ? p[idx].remt : quantum;
        p[idx].remt -= execute;
        currenttime += execute;
         gantt_pid[g_idx] = p[idx].pid;
        gantt_time[g_idx++] = currenttime;
        for(int i=0;i<n;i++){
            if(!visited[i]&&p[i].at<=currenttime){
                queue[rear++]=i;
                visited[i]=true;
             
            }
        }
        if(p[idx].remt>0){
            queue[rear++]=idx;
        }
        else{
            p[idx].ct=currenttime;
            p[idx].tat=p[idx].ct-p[idx].at;
            p[idx].wt=p[idx].tat-p[idx].bt;
            completed++;
        }
        if(front==rear&&completed<n){
            for(int i=0;i<n;i++){
                if(!visited[i]){
                    queue[rear++]=i;
                    visited[i]=true;
                    break;
                }
            }
        }
    }
}
void printGantt(struct Process p[],int n_steps) {
    printf("\nGantt Chart:\n ");
    for (int i = 0; i < n_steps; i++) printf("--------");
    printf("\n|");
    for (int i = 0; i < n_steps; i++) printf("\tP%d\t|", gantt_pid[i]);
    printf("\n ");
    for (int i = 0; i < n_steps; i++) printf("--------");
    printf("\n%d\t",p[0].at); // Starting time
    for (int i = 0; i < n_steps; i++) printf("\t%d\t", gantt_time[i]);
    printf("\n");
}

void display(struct Process p[],int n){
    float avgtat=0,avgwt=0,avgrt=0;
    printf("\nPID\tAT\tBT\tFT\tCT\tTAT\tWT\tRT\n");
    for(int i=0;i<n;i++){
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",p[i].pid, p[i].at, p[i].bt , p[i].ft , p[i].ct ,p[i].tat ,p[i].wt ,p[i].rt);
        avgtat+=p[i].tat;
        avgwt+=p[i].wt;
        avgrt+=p[i].rt;
    }
    printf("TAT average= %.2f\nWt avrage= %.2f\nRT average= %.2f\n", avgtat/n,avgwt/n,avgrt/n);
}
int main(){
    int n, quantum;
    printf("enter number of processes: ");
    scanf("%d",&n);
    printf("enter time quantum: ");
    scanf("%d",&quantum);
    struct Process p[n];
    for(int i=0;i<n;i++){
        printf("enter process id, arrival and burst time: ");
        scanf("%d%d%d",&p[i].pid,&p[i].at,&p[i].bt);
        p[i].remt=p[i].bt;
        p[i].ft=-1;
    }
    roundRobin(p,n,quantum);
    display(p,n);
    printGantt(p,g_idx);
    return 0;
}