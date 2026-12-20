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
    const int quanta[] = {2, 4, 8};
    int remaining[count], level[count], used[count], ready_since[count];
    int starts[count], completion[count];
    for (int i = 0; i < count; ++i)
    {
        if (processes[i].arrival < 0 || processes[i].burst <= 0) return;
        remaining[i] = processes[i].burst;
        level[i] = 0;
        used[i] = 0;
        ready_since[i] = processes[i].arrival;
        starts[i] = -1;
        completion[i] = 0;
    }
    int time = 0, finished = 0;
    printf("MLFQ (quanta 2/4/8, boost every 20 ticks): ");
    while (finished < count)
    {
        if (time > 0 && time % 20 == 0)
            for (int i = 0; i < count; ++i)
                if (remaining[i] > 0)
                {
                    level[i] = 0;
                    used[i] = 0;
                }
        int selected = -1;
        for (int i = 0; i < count; ++i)
            if (remaining[i] > 0 && processes[i].arrival <= time &&
                (selected < 0 || level[i] < level[selected] ||
                 (level[i] == level[selected] && ready_since[i] < ready_since[selected])))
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
        ++used[selected];
        ++time;
        ready_since[selected] = time;
        if (remaining[selected] == 0)
        {
            completion[selected] = time;
            ++finished;
        }
        else if (used[selected] == quanta[level[selected]])
        {
            if (level[selected] < 2) ++level[selected];
            used[selected] = 0;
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
    const Process processes[] = {{1, 0, 12}, {2, 1, 5}, {3, 2, 3}};
    schedule(processes, 3);
    return 0;
}
