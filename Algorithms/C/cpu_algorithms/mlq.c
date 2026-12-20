#include <stdio.h>

typedef struct
{
    int id;
    int arrival;
    int burst;
    int queue;
} Process;

static void schedule(const Process processes[], int count)
{
    if (count <= 0) return;
    int remaining[count], ready_since[count], starts[count], completion[count];
    for (int i = 0; i < count; ++i)
    {
        if (processes[i].arrival < 0 || processes[i].burst <= 0 || processes[i].queue < 0) return;
        remaining[i] = processes[i].burst;
        ready_since[i] = processes[i].arrival;
        starts[i] = -1;
        completion[i] = 0;
    }
    int time = 0, finished = 0;
    printf("MLQ (lower queue number has higher priority): ");
    while (finished < count)
    {
        int selected = -1;
        for (int i = 0; i < count; ++i)
            if (remaining[i] > 0 && processes[i].arrival <= time &&
                (selected < 0 || processes[i].queue < processes[selected].queue ||
                 (processes[i].queue == processes[selected].queue && ready_since[i] < ready_since[selected])))
                selected = i;
        if (selected < 0)
        {
            int next = 2147483647;
            for (int i = 0; i < count; ++i)
                if (remaining[i] > 0 && processes[i].arrival < next) next = processes[i].arrival;
            printf("idle@%d ", time);
            time = next;
            continue;
        }
        if (starts[selected] < 0) starts[selected] = time;
        printf("P%d@%d ", processes[selected].id, time);
        --remaining[selected];
        ++time;
        ready_since[selected] = time;
        if (remaining[selected] == 0)
        {
            completion[selected] = time;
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
    const Process processes[] = {{1, 0, 5, 1}, {2, 0, 3, 0}, {3, 1, 2, 1}};
    schedule(processes, 3);
    return 0;
}
