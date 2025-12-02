#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INF INT_MAX

// Graph yapısı
struct Graph
{
    int V, E;
    int **adj;
};

// Graph oluştur
struct Graph *createGraph(int V, int E)
{
    struct Graph *graph = (struct Graph *)malloc(sizeof(struct Graph));
    graph->V = V;
    graph->E = E;
    graph->adj = (int **)malloc(V * sizeof(int *));
    for (int i = 0; i < V; i++)
    {
        graph->adj[i] = (int *)malloc(V * sizeof(int));
        for (int j = 0; j < V; j++)
            graph->adj[i][j] = INF; // Başlangıçta tüm mesafeler sonsuz
    }
    return graph;
}

// Kenar ekle
void addEdge(struct Graph *graph, int src, int dest, int weight)
{
    graph->adj[src][dest] = weight;
}

// Bellman-Ford algoritması
void bellmanFord(struct Graph *graph, int src)
{
    int V = graph->V;
    int dist[V];

    // Uzaklıkları sonsuz olarak başlat
    for (int i = 0; i < V; i++)
        dist[i] = INF;
    dist[src] = 0;

    // Bellman-Ford algoritması
    for (int i = 0; i < V - 1; i++)
    {
        for (int u = 0; u < V; u++)
        {
            for (int v = 0; v < V; v++)
            {
                if (graph->adj[u][v] != INF && dist[u] != INF && dist[u] + graph->adj[u][v] < dist[v])
                {
                    dist[v] = dist[u] + graph->adj[u][v];
                }
            }
        }
    }

    // Negatif döngü kontrolü
    for (int u = 0; u < V; u++)
    {
        for (int v = 0; v < V; v++)
        {
            if (graph->adj[u][v] != INF && dist[u] != INF && dist[u] + graph->adj[u][v] < dist[v])
            {
                printf("Graf negatif ağırlıklı döngü içeriyor.\n");
                return;
            }
        }
    }

    // Sonuçları yazdır
    printf("Bellman-Ford algoritması ile hesaplanan sonuçlar:\n");
    for (int i = 0; i < V; i++)
        printf("Düğüm %d için en kısa yol: %d\n", i, dist[i]);
}

// Dijkstra algoritması
void dijkstra(struct Graph *graph, int src)
{
    int V = graph->V;
    int dist[V];
    int visited[V];

    // Uzaklıkları sonsuz olarak başlat
    for (int i = 0; i < V; i++)
    {
        dist[i] = INF;
        visited[i] = 0;
    }
    dist[src] = 0;

    // Dijkstra algoritması
    for (int count = 0; count < V - 1; count++)
    {
        int min = INF, u;
        for (int i = 0; i < V; i++)
            if (visited[i] == 0 && dist[i] <= min)
                min = dist[i], u = i;
        visited[u] = 1;
        for (int v = 0; v < V; v++)
            if (!visited[v] && graph->adj[u][v] && dist[u] != INF && dist[u] + graph->adj[u][v] < dist[v])
                dist[v] = dist[u] + graph->adj[u][v];
    }

    // Sonuçları yazdır
    printf("Dijkstra algoritması ile hesaplanan sonuçlar:\n");
    for (int i = 0; i < V; i++)
        printf("Düğüm %d için en kısa yol: %d\n", i, dist[i]);
}

int main()
{
    int V, E;
    FILE *fp;
    fp = fopen("graph.txt", "r");
    if (fp == NULL)
    {
        perror("Dosya açılamadı");
        return EXIT_FAILURE;
    }
    fscanf(fp, "%d %d", &V, &E);

    struct Graph *graph = createGraph(V, E);

    for (int i = 0; i < E; i++)
    {
        int src, dest, weight;
        fscanf(fp, "%d %d %d", &src, &dest, &weight);
        addEdge(graph, src, dest, weight);
    }

    fclose(fp);

    bellmanFord(graph, 0);
    dijkstra(graph, 0);

    return 0;
}
