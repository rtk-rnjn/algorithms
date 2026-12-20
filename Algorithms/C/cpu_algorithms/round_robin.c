#include <stdio.h>

typedef struct
{
    int id;
    int arrival;
    int burst;
} Process;

static void schedule(const Process processes[], int count, int quantum)
{
    if (count <= 0 || quantum <= 0) return;
    int order[count], remaining[count], starts[count], completion[count], queue[count];
    for (int i = 0; i < count; ++i)
    {
        if (processes[i].arrival < 0 || processes[i].burst <= 0) return;
        order[i] = i;
        remaining[i] = processes[i].burst;
        starts[i] = -1;
        completion[i] = 0;
    }
    for (int i = 0; i < count; ++i)
        for (int j = i + 1; j < count; ++j)
            if (processes[order[j]].arrival < processes[order[i]].arrival)
            {
                int temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
    int head = 0, tail = 0, queued = 0, next = 0, time = 0, finished = 0;
    printf("Round Robin (q=%d): ", quantum);
    while (finished < count)
    {
        if (queued == 0 && next < count && time < processes[order[next]].arrival)
        {
            printf("idle[%d,%d) ", time, processes[order[next]].arrival);
            time = processes[order[next]].arrival;
        }
        while (next < count && processes[order[next]].arrival <= time)
        {
            queue[tail] = order[next++];
            tail = (tail + 1) % count;
            ++queued;
        }
        int index = queue[head];
        head = (head + 1) % count;
        --queued;
        if (starts[index] < 0) starts[index] = time;
        int duration = remaining[index] < quantum ? remaining[index] : quantum;
        printf("P%d[%d,%d) ", processes[index].id, time, time + duration);
        time += duration;
        remaining[index] -= duration;
        while (next < count && processes[order[next]].arrival <= time)
        {
            queue[tail] = order[next++];
            tail = (tail + 1) % count;
            ++queued;
        }
        if (remaining[index] > 0)
        {
            queue[tail] = index;
            tail = (tail + 1) % count;
            ++queued;
        }
        else
        {
            completion[index] = time;
            ++finished;
        }
    }
    printf("\nID WT TAT RT\n");
    for (int i = 0; i < count; ++i)
    {
        int turnaround = completion[i] - processes[i].arrival;
        printf("%d %d %d %d\n", processes[i].id, turnaround - processes[i].burst,
               turnaround, starts[i] - processes[i].arrival);
    }
}

int main(void)
{
    const Process processes[] = {{1, 0, 5}, {2, 1, 3}, {3, 2, 1}};
    schedule(processes, 3, 2);
    return 0;
}
