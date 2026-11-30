#include<stdlib.h>
#include <stdio.h>

#define MAX 2
#define LEN(p) (size_t)(sizeof(p)/sizeof(p[0]))

typedef struct {
    int pid;
    int priority;
    int arrival_time;
    int burst;
    int wait;
    int turnaround;
} Process;

static int arrival_time_comp(const void *x, const void *y){
    const Process *p1 = x;
    const Process *p2 = y;

    return (p1->arrival_time - p2->arrival_time);
}

static int by_priority(const void *x, const void *y){
    const Process *p1 = x;
    const Process *p2 = y;

    if(p1->priority != p2->priority) return p1->priority - p2->priority;
    return p1->arrival_time - p2->arrival_time;
}

static int by_burst(const void *x, const void *y){
    const Process *p1 = x;
    const Process *p2 = y;

    if(p1->burst != p2->burst) return p1->burst - p2->burst;
    return p1->arrival_time -p2->arrival_time;
}

int fill_process(Process *p){

    for(int i = 0; i <MAX; i++){
        p[i].pid = i;
        printf("Enter the tuple with a single space: <priority, burst, arrival_time>");
        if(! scanf("%d %d %d", &p[i].priority, &p[i].burst, &p[i].arrival_time)){
            fprintf(stderr, "[INFO]: fill_process: Failed to take userinput");
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}

void print_parray(Process p[]){
    for(int i = 0; i < MAX; i++){
        printf("\nPROCESS ID: %d\n", p[i].pid);
        printf("\t priority:%d\n\t burst:%d\n\t wait:%d\n\t turnaround:%d\n",
               p[i].priority,
               p[i].burst,
               p[i].wait,
               p[i].turnaround);
    }

}


void stats(Process p[]) {
    int time = 0;

    for (int i = 0; i < MAX; ++i) {
        if (time < p[i].arrival_time) time = p[i].arrival_time;
        
        p[i].wait = time - p[i].arrival_time;
        time += p[i].burst;
        p[i].turnaround = time - p[i].arrival_time;

        printf(" Process %d Stats \n \t wait: %d\n\t time: %d \n\t TAT: %d \n\t",
               p[i].pid, p[i].wait, time, p[i].turnaround);
    }
}


int main(){

    Process p[MAX];
    fill_process(p);
    print_parray(p);

    printf("Choose Algorithm: \t\n 1. FCFS \t\n 2.SFJ \t\n 3.Priority\n");

    int choice = 1;
    fflush(stdin);

    scanf("%d", &choice);
    size_t p_sz = sizeof(p[0]);
    
    switch (choice) {
        case 1:
            qsort(p, MAX, p_sz, arrival_time_comp);
            print_parray(p);
            stats(p); break;
        case 2:
            qsort(p, MAX, p_sz, by_burst);
            print_parray(p);
            stats(p);
            break;
        case 3:
            qsort(p, MAX, p_sz, by_priority);
            print_parray(p);
            stats(p);
            break;
        default:
            perror("Invalid Option");
        }
    
    return 0;
    
}
