#include <stdio.h>

typedef struct
{
    int id;
    int arrival;
    int burst;
    int user;
    int share;
} Process;

static void schedule(const Process processes[], int count)
{
    if (count <= 0) return;
    int remaining[count], used[count], starts[count], completion[count];
    for (int i = 0; i < count; ++i)
    {
        if (processes[i].arrival < 0 || processes[i].burst <= 0 || processes[i].share <= 0) return;
        remaining[i] = processes[i].burst;
        used[i] = 0;
        starts[i] = -1;
        completion[i] = 0;
        for (int j = 0; j < i; ++j)
            if (processes[j].user == processes[i].user && processes[j].share != processes[i].share) return;
    }
    int time = 0, finished = 0;
    printf("Fair Share: ");
    while (finished < count)
    {
        int selected = -1;
        double best = 0.0;
        for (int i = 0; i < count; ++i)
        {
            if (remaining[i] == 0 || processes[i].arrival > time) continue;
            int group_used = 0;
            for (int j = 0; j < count; ++j)
                if (processes[j].user == processes[i].user) group_used += used[j];
            double ratio = (double)group_used / processes[i].share;
            if (selected < 0 || ratio < best)
            {
                selected = i;
                best = ratio;
            }
        }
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
    const Process processes[] = {{1, 0, 5, 1, 1}, {2, 0, 5, 2, 2}};
    schedule(processes, 2);
    return 0;
}
