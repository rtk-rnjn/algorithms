#include <stdio.h>

typedef struct
{
    int id;
    int arrival;
    int burst;
} Process;

static void schedule(const Process processes[], int count)
{
    if (count <= 0) return;
    int done[count], starts[count], completion[count];
    for (int i = 0; i < count; ++i)
    {
        if (processes[i].arrival < 0 || processes[i].burst <= 0) return;
        done[i] = 0;
        starts[i] = -1;
        completion[i] = 0;
    }
    int time = 0, finished = 0;
    printf("HRRN: ");
    while (finished < count)
    {
        int selected = -1;
        double best = -1.0;
        for (int i = 0; i < count; ++i)
            if (!done[i] && processes[i].arrival <= time)
            {
                double ratio = (double)(time - processes[i].arrival + processes[i].burst) /
                               (double)processes[i].burst;
                if (ratio > best)
                {
                    selected = i;
                    best = ratio;
                }
            }
        if (selected < 0)
        {
            int next = 2147483647;
            for (int i = 0; i < count; ++i)
                if (!done[i] && processes[i].arrival < next) next = processes[i].arrival;
            printf("idle[%d,%d) ", time, next);
            time = next;
            continue;
        }
        starts[selected] = time;
        time += processes[selected].burst;
        completion[selected] = time;
        done[selected] = 1;
        ++finished;
        printf("P%d[%d,%d) ", processes[selected].id, starts[selected], time);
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
    const Process processes[] = {{1, 0, 7}, {2, 2, 4}, {3, 4, 1}};
    schedule(processes, 3);
    return 0;
}
