#include <stdio.h>
#include <limits.h>

#define V 10 // maximum number of vertices

// Function to find the vertex with the minimum distance value
int minDistance(int dist[], int visited[], int vertices) {
    int min = INT_MAX, min_index;
    for (int v = 0; v < vertices; v++) {
        if (!visited[v] && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

// Dijkstra's algorithm
void dijkstra(int graph[V][V], int src, int vertices) {
    int dist[V];      // dist[i] holds shortest distance from src to i
    int visited[V];   // visited[i] is true if vertex i is processed

    // Initialize distances as infinite and visited[] as false
    for (int i = 0; i < vertices; i++) {
        dist[i] = INT_MAX;
        visited[i] = 0;
    }

    // Distance to source is always 0
    dist[src] = 0;

    // Find shortest path for all vertices
    for (int count = 0; count < vertices - 1; count++) {
        int u = minDistance(dist, visited, vertices);
        visited[u] = 1;

        // Update dist[v] for adjacent vertices of u
        for (int v = 0; v < vertices; v++) {
            if (!visited[v] && graph[u][v] && dist[u] != INT_MAX &&
                dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    // Print the shortest distances
    printf("\nVertex\tDistance from Source\n");
    for (int i = 0; i < vertices; i++) {
        printf("%d\t%d\n", i, dist[i]);
    }
}

int main() {
    int vertices;
    int graph[V][V];
    int src;

    printf("Enter number of vertices (max %d): ", V);
    scanf("%d", &vertices);

    printf("Enter the adjacency matrix (0 for no edge):\n");
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    printf("Enter the source vertex: ");
    scanf("%d", &src);

    dijkstra(graph, src, vertices);

    return 0;
}