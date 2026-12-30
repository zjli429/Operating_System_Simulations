#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue.h"

static int min2(int a, int b){ return a < b ? a : b; }

int t=0;
int in_process=0, finish=0;//no of arrived and finished processes. current = in_process - finish
void outprint(int time_x, int time_y, int pid, int arrival_time, int remaining_time);

void clear_service(Process* proc, int proc_num){//clear service time of all processes
    for(int i=0;i<proc_num;i++){
        proc[i].service_time = 0;
    }
}

void ID_insert(LinkedQueue *current_process, Process cur){// insert process into current_process by id
    if(IsEmptyQueue(current_process)){
        EnQueue(current_process, cur);
        return;
    }
    LinkedList* node = (LinkedList*)malloc(sizeof(LinkedList));
    node->proc = cur;
    node->next = NULL;
    Node pt = current_process;
    while(pt->next!=NULL){
        if(pt->next->proc.process_id<cur.process_id){
            node->next = pt->next;
            pt->next = node;
            return;
        }
        pt=pt->next;
    }
    pt->next = node;
}

void boost(LinkedQueue **ProcessQueue, int queue_num){//boost all processes to the highest priority in increasing id
    LinkedQueue *tmp = InitQueue(ProcessQueue[queue_num-1]->time_slice);
    tmp->allotment_time = ProcessQueue[queue_num-1]->allotment_time;
    for (int i = 0; i < queue_num; i++) {         
        while (!IsEmptyQueue(ProcessQueue[i])) {
            Process p = DeQueue(ProcessQueue[i]);
            p.service_time = 0;
            ID_insert(tmp, p);
        }
    }
    ProcessQueue[queue_num-1] = tmp;
}

void execute(LinkedQueue **ProcessQueue, int queue_id, int period, Process* proc, int proc_num, int queue_num){//execute the first process in ProcessQueue
    Process cur = DeQueue(ProcessQueue[queue_id]);
    int t_slice = ProcessQueue[queue_id]->time_slice;
    int t_allot = ProcessQueue[queue_id]->allotment_time;
    int duration = min2(min2(t_slice, cur.execution_time), period - t%period);//this process runs until it it finished, current slice ends or time for boost
    cur.execution_time-=duration;
    t+=duration;
    cur.service_time+=duration;
    outprint(t-duration, t, cur.process_id, cur.arrival_time, cur.execution_time);

    while(in_process<proc_num && t>proc[in_process].arrival_time){//if new process arrives during execution, add it to the queue before taking care of current's finish
        EnQueue(ProcessQueue[queue_num-1], proc[in_process]);
        in_process++;
    }
    if(cur.execution_time<=0){//finished
        finish++;
    }
    else if(cur.execution_time>0&&cur.service_time>=ProcessQueue[queue_id]->allotment_time&&queue_id>0){//demote
        cur.service_time = 0;//reset service time of queue
        EnQueue(ProcessQueue[queue_id-1], cur);
    }
    else{
        EnQueue(ProcessQueue[queue_id], cur);//put it back to the same queue
    }
}

// Implement by students
void scheduler(Process* proc, LinkedQueue** ProcessQueue, int proc_num, int queue_num, int period){
    printf("Process number: %d\n", proc_num);
    for (int i = 0;i < proc_num; i++)
        printf("%d %d %d\n", proc[i].process_id, proc[i].arrival_time, proc[i].execution_time);

    printf("\nQueue number: %d\n", queue_num);
    printf("Period: %d\n", period);
    for (int i = 0;i < queue_num; i++){
        printf("%d %d %d\n", i, ProcessQueue[i]->time_slice, ProcessQueue[i]->allotment_time);
    }

    clear_service(proc, proc_num);//initialize service time

    while(finish<proc_num){//not all finished
        //1. add all new due now (the finished process is already handled in the previous loop end)
        while(in_process<proc_num && t==proc[in_process].arrival_time){
            // add process to the lowest priority queue
            EnQueue(ProcessQueue[queue_num-1], proc[in_process]);
            in_process++;
        }
        //2. boost 
        if(t%period==0&&t>0){
            boost(ProcessQueue, queue_num);
        }
        int i;
        for(i=queue_num-1;i>=0;i--){//execute the first process in the highest priority queue that is not empty
            if(!IsEmptyQueue(ProcessQueue[i])){
                execute(ProcessQueue, i, period, proc, proc_num, queue_num);
                break;
            }
        }
        if(in_process<proc_num&&i<0){
            t = proc[in_process].arrival_time;//empty CPU, jump to next arrival time
        }
    /*
       an example of outprint function,
       it will output "Time_slot:1-2, pid:3, arrival-time:4, remaining_time:5" to output.log file.
    */
    //outprint(1,2,3,4,5);
    }
}

