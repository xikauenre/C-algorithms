#include <stdio.h>
#include <limits.h>

#define N 9
#define INF 1000000

typedef struct {
    int from;
    int to;
    int weight;
} Edge;

typedef struct {
    int matrix[N][N];
} Graph;

typedef struct {
    int path[N];
    int length;
    int total;
} Route;

typedef struct {
    int distances[N];
    int previous[N];
} BellmanFordResult;

typedef struct {
    int distances[N][N];
    int previous[N][N];
} FloydWarshallResult;

void initRoute(Route *r) {
    r->length = 0;
    r->total = 0;
}

void addToRoute(Route *r, int node, int cost) {
    if (r->length < N) {
        if (r->length > 0) {
            r->total += cost;
        }
        r->path[r->length] = node;
        r->length++;
    }
}

void showRoute(const Route *r) {
    if (r->length == 0) {
        printf("путь отсутствует");
        return;
    }
    
    for (int i = 0; i < r->length; i++) {
        printf("%d", r->path[i] + 1);
        if (i < r->length - 1) {
            printf(" -> ");
        }
    }
}

void initGraph(Graph *g) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            g->matrix[i][j] = INF;
        }
    }
}

void addEdge(Graph *g, int from, int to, int weight) {
    if (from >= 0 && from < N && to >= 0 && to < N) {
        g->matrix[from][to] = weight;
    }
}

void buildGraph(Graph *g, Edge edges[], int edgeCount) {
    for (int i = 0; i < edgeCount; i++) {
        addEdge(g, edges[i].from, edges[i].to, edges[i].weight);
    }
}

void runBellmanFord(const Graph *g, int start, BellmanFordResult *result) {
    for (int i = 0; i < N; i++) {
        result->distances[i] = INF;
        result->previous[i] = -1;
    }
    result->distances[start] = 0;

    for (int phase = 1; phase <= N - 1; phase++) {
        for (int u = 0; u < N; u++) {
            for (int v = 0; v < N; v++) {
                if (g->matrix[u][v] != INF && result->distances[u] != INF) {
                    if (result->distances[u] + g->matrix[u][v] < result->distances[v]) {
                        result->distances[v] = result->distances[u] + g->matrix[u][v];
                        result->previous[v] = u;
                    }
                }
            }
        }
    }

    printf("\nИтоговая матрица кратчайших расстояний (Форда–Беллмана) из узла %d ---\n", start + 1);
    printf("     ");
    for (int i = 0; i < N; i++) {
        printf("%5d", i + 1);
    }
    printf("\n");
    
    printf("    ");
    for (int i = 0; i < N; i++) {
        printf("-----");
    }
    printf("\n");
    
    printf("Расст |");
    for (int i = 0; i < N; i++) {
        if (result->distances[i] >= INF) {
            printf("%5s", "INF");
        } else {
            printf("%5d", result->distances[i]);
        }
    }
    printf("\n");
}

void extractBellmanPath(const BellmanFordResult *bf, const Graph *g, int start, int end, Route *route) {
    initRoute(route);
    
    if (bf->distances[end] >= INF) {
        return;
    }
    
    int temp[N];
    int pos = 0;
    int current = end;
    
    while (current != -1) {
        temp[pos++] = current;
        current = bf->previous[current];
    }
    
    for (int i = pos - 1; i >= 0; i--) {
        int cost = 0;
        if (i < pos - 1) {
            int from = temp[i + 1];
            int to = temp[i];
            cost = g->matrix[from][to];
        }
        addToRoute(route, temp[i], cost);
    }
}

void runFloydWarshall(const Graph *g, FloydWarshallResult *result) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j) {
                result->distances[i][j] = 0;
            } else if (g->matrix[i][j] < INF) {
                result->distances[i][j] = g->matrix[i][j];
            } else {
                result->distances[i][j] = INF;
            }
            result->previous[i][j] = (g->matrix[i][j] < INF && i != j) ? i : -1;
        }
    }

    for (int k = 0; k < N; k++) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (result->distances[i][k] != INF && result->distances[k][j] != INF &&
                    result->distances[i][k] + result->distances[k][j] < result->distances[i][j]) {
                    result->distances[i][j] = result->distances[i][k] + result->distances[k][j];
                    result->previous[i][j] = result->previous[k][j];
                }
            }
        }
    }
}

void showFloydMatrix(const FloydWarshallResult *fw) {
    printf("\nМатрица кратчайших расстояний (Флойд–Уоршелл) ---\n");
    printf("     ");
    for (int i = 0; i < N; i++) {
        printf("%5d", i + 1);
    }
    printf("\n");
    
    for (int i = 0; i < N; i++) {
        printf("%2d |", i + 1);
        for (int j = 0; j < N; j++) {
            if (fw->distances[i][j] >= INF) {
                printf("%5s", "-");
            } else {
                printf("%5d", fw->distances[i][j]);
            }
        }
        printf("\n");
    }
}

void extractFloydPath(const FloydWarshallResult *fw, const Graph *g, int start, int end, Route *route) {
    initRoute(route);
    
    if (fw->distances[start][end] >= INF) {
        return;
    }
    
    int stack[N];
    int top = -1;
    stack[++top] = end;
    
    int current = end;
    while (current != start) {
        int prev = fw->previous[start][current];
        if (prev == -1) {
            initRoute(route);
            return;
        }
        stack[++top] = prev;
        current = prev;
    }
    
    while (top >= 0) {
        int node = stack[top--];
        int cost = 0;
        
        if (route->length > 0) {
            int prevNode = route->path[route->length - 1];
            cost = g->matrix[node][prevNode];
        }
        
        addToRoute(route, node, cost);
    }
}

void run_program5(void) {
    Graph graph;
    FloydWarshallResult fw;
    BellmanFordResult bf;
    Route bellmanRoute, floydRoute;
    
    initGraph(&graph);
    
    Edge edges[] = {
        {0, 8, 20}, 
        {0, 7, 3}, 
        {0, 6, 1}, 
        {0, 1, 2},
        {1, 7, 3}, 
        {1, 4, 4}, 
        {1, 2, 5},
        {2, 3, 6},
        {3, 8, 6},
        {4, 6, 6}, 
        {4, 5, 9},
        {5, 1, 6},
        {6, 7, 4}, 
        {6, 8, 1}
    };
    
    int edgeCount = sizeof(edges) / sizeof(edges[0]);
    buildGraph(&graph, edges, edgeCount);
    
    printf("Граф содержит %d вершин и %d ребер\n", N, edgeCount);
    
    int start, end;
    printf("Введите начальный узел (1-%d): ", N);
    scanf("%d", &start);
    
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    
    if (start < 1 || start > N) { 
        printf("Неверный узел\n"); 
        return;
    }

    printf("Введите конечный узел (1-%d): ", N);
    scanf("%d", &end);
    
    while ((c = getchar()) != '\n' && c != EOF);
    
    if (end < 1 || end > N) { 
        printf("Неверный узел\n"); 
        return;
    }

    // Алгоритм Форда-Беллмана
    runBellmanFord(&graph, start - 1, &bf);
    extractBellmanPath(&bf, &graph, start - 1, end - 1, &bellmanRoute);
    
    // Алгоритм Флойда-Уоршелла
    runFloydWarshall(&graph, &fw);
    showFloydMatrix(&fw);
    extractFloydPath(&fw, &graph, start - 1, end - 1, &floydRoute);

    printf("\n=== СРАВНЕНИЕ РЕЗУЛЬТАТОВ ===\n\n");
    
    printf("Форд-Беллман: путь %d -> %d: ", start, end);
    if (bellmanRoute.length > 0) {
        showRoute(&bellmanRoute);
        printf(" (стоимость %d)\n", bf.distances[end - 1]);
    } else {
        printf("путь недостижим\n");
    }
    
    printf("Флойд-Уоршелл: путь %d -> %d: ", start, end);
    if (floydRoute.length > 0) {
        showRoute(&floydRoute);
        printf(" (стоимость %d)\n", fw.distances[start - 1][end - 1]);
    } else {
        printf("путь недостижим\n");
    }
    
    if (bellmanRoute.length > 0 && floydRoute.length > 0) {
        if (bf.distances[end - 1] == fw.distances[start - 1][end - 1]) {
            printf("\n✓ Результаты совпадают!\n");
        } else {
            printf("\n✗ Результаты различаются!\n");
        }
    }
}