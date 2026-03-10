#include<stdio.h>
#define MAX 20
typedef struct firstcomefirstserve{
    int pid;
    int at;
    int bt;
    int tat;
    int ct ;
    int ft;
    int wt;
    int rt;
}fcfs;
fcfs process[MAX];
void sort(int n){
    fcfs temp;
    for(int i=0;i<n;i++){
        for(int j=0;j<(n-1);j++){
            if(process[j].at>process[(j+1)].at){
                temp=process[j];
                process[j]=process[(j+1)];
                process[(j+1)]=temp;
            }
        }
    }

}
void fcfs_function(int n){
    process[0].ct=process[0].at+process[0].bt;
    process[0].ft=process[0].at;
    for(int i=1;i<n;i++){
        process[i].ct=process[(i-1)].ct+process[i].bt;
        process[i].ft=process[(i-1)].ct;
    }
        for(int i=0;i<n;i++){
        process[i].tat=process[i].ct-process[i].at;
        process[i].wt=process[i].tat-process[i].bt;
        process[i].rt=process[i].ft-process[i].at;
    }

}
void display(int n){
    float tat_avg=0,wt_avg=0,rt_avg=0;
    printf("pid |at  |bt  |ft   |ct   | tat  | wt  | rt  |\n");
for(int i=0;i<n;i++){
    tat_avg=tat_avg+process[i].tat;
    wt_avg=wt_avg+process[i].wt;
    rt_avg=rt_avg+process[i].rt;
    printf("%d   | %d   | %d   | %d   | %d   | %d   | %d   | %d  | \n",process[i].pid,process[i].at,process[i].bt,process[i].ft,process[i].ct,process[i].tat,process[i].wt,process[i].rt);
}
printf("TAT average= %f , WT average= %f , RT average= %f", (tat_avg/n),(wt_avg/n),(rt_avg/n));
}
int main(){
    int n;
    printf("enter number of processes");
    scanf("%d",&n);
    printf("enter details");
    for(int i=0;i<n;i++){
        printf("enter process id: ");
        scanf("%d",&process[i].pid);
        printf("enter arival time and burst time: ");
        scanf("%d%d",&process[i].at, &process[i].bt);
    }
    sort(n);
    fcfs_function(n);
    display(n);
    return 0;
}