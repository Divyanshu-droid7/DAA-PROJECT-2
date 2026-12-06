#include <stdio.h>

#define INF 1000000000000000000LL   /* 1e18 */
#define MAX_V 100
#define MAX_E 1000

typedef struct { int u, v; long long w; } Edge;

/* Returns 1 if a negative cycle is reachable from src, else 0. */
int bellmanFord(int n, int m, Edge edges[], int src,
                long long dist[], int parent[]) {
    for (int i = 0; i < n; i++) { dist[i] = INF; parent[i] = -1; }
    dist[src] = 0;

    for (int pass = 1; pass <= n - 1; pass++) {
        int updated = 0;
        for (int j = 0; j < m; j++) {
            int u = edges[j].u, v = edges[j].v;
            long long w = edges[j].w;
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                updated = 1;
            }
        }
        if (!updated) break;          /* early exit */
    }

    for (int j = 0; j < m; j++) {     /* extra pass: cycle check */
        int u = edges[j].u, v = edges[j].v;
        if (dist[u] != INF && dist[u] + edges[j].w < dist[v])
            return 1;
    }
    return 0;
}

void printPath(const int parent[], int v) {
    if (v == -1) return;
    printPath(parent, parent[v]);
    printf("%d ", v);
}

int main(void) {
    int n = 5, src = 0;
    Edge edges[MAX_E] = {
        {0,1,6}, {0,2,7}, {1,2,8}, {1,3,5}, {1,4,-4},
        {2,3,-3}, {2,4,9}, {3,1,-2}, {4,0,2}, {4,3,7}
    };
    int m = 10;
    long long dist[MAX_V];
    int parent[MAX_V];

    if (bellmanFord(n, m, edges, src, dist, parent)) {
        printf("Negative weight cycle detected!\n");
        return 0;
    }
    for (int v = 0; v < n; v++) {
        printf("Vertex %d: ", v);
        if (dist[v] == INF) printf("unreachable\n");
        else {
            printf("dist = %lld, path = ", dist[v]);
            printPath(parent, v);
            printf("\n");
        }
    }
    return 0;
}
