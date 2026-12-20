#include <stdio.h>
#include <stdlib.h>

typedef struct Edge
{
    int vertex;
    int weight;
    struct Edge *next;
} Edge;

typedef struct
{
    Edge **adjacency;
    int vertices;
    int directed;
} Graph;

int graph_init(Graph *graph, int vertices, int directed)
{
    if (vertices < 0) return 0;
    graph->adjacency = vertices ? calloc((size_t)vertices, sizeof(Edge *)) : NULL;
    if (vertices && graph->adjacency == NULL) return 0;
    graph->vertices = vertices;
    graph->directed = directed != 0;
    return 1;
}

static int add_arc(Graph *graph, int source, int destination, int weight)
{
    Edge *edge = malloc(sizeof(Edge));
    if (edge == NULL) return 0;
    *edge = (Edge){destination, weight, graph->adjacency[source]};
    graph->adjacency[source] = edge;
    return 1;
}

int graph_add_edge(Graph *graph, int source, int destination, int weight)
{
    if (source < 0 || source >= graph->vertices || destination < 0 || destination >= graph->vertices) return 0;
    if (!add_arc(graph, source, destination, weight)) return 0;
    if (!graph->directed && !add_arc(graph, destination, source, weight))
    {
        Edge *edge = graph->adjacency[source];
        graph->adjacency[source] = edge->next;
        free(edge);
        return 0;
    }
    return 1;
}

int graph_breadth_first_search(const Graph *graph, int start, int *order, size_t capacity, size_t *length)
{
    if (start < 0 || start >= graph->vertices || capacity < (size_t)graph->vertices) return 0;
    int *visited = calloc((size_t)graph->vertices, sizeof(int));
    int *queue = graph->vertices ? malloc((size_t)graph->vertices * sizeof(int)) : NULL;
    if (graph->vertices && (visited == NULL || queue == NULL))
    {
        free(visited);
        free(queue);
        return 0;
    }
    size_t head = 0, tail = 0;
    queue[tail++] = start;
    visited[start] = 1;
    *length = 0;
    while (head < tail)
    {
        int vertex = queue[head++];
        order[(*length)++] = vertex;
        for (Edge *edge = graph->adjacency[vertex]; edge != NULL; edge = edge->next)
        {
            if (!visited[edge->vertex])
            {
                visited[edge->vertex] = 1;
                queue[tail++] = edge->vertex;
            }
        }
    }
    free(visited);
    free(queue);
    return 1;
}

void graph_free(Graph *graph)
{
    if (graph->adjacency != NULL)
    {
        for (int i = 0; i < graph->vertices; ++i)
        {
            Edge *edge = graph->adjacency[i];
            while (edge != NULL)
            {
                Edge *next = edge->next;
                free(edge);
                edge = next;
            }
        }
    }
    free(graph->adjacency);
    *graph = (Graph){NULL, 0, 0};
}

int main(void)
{
    Graph graph;
    int order[3];
    size_t length;
    if (!graph_init(&graph, 3, 0)) return 1;
    graph_add_edge(&graph, 0, 1, 4);
    if (graph_breadth_first_search(&graph, 0, order, 3, &length))
    {
        for (size_t i = 0; i < length; ++i) printf("%d ", order[i]);
        printf("\n");
    }
    graph_free(&graph);
    return 0;
}
