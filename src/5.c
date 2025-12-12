#include <stdio.h>
#include <limits.h>

#define N 9
#define INF 1000000

void printMatrixFB(int dist[N]) {
    for(int i=0;i<N;i++)
        if(dist[i]>=INF) printf("%5s","INF");
        else printf("%5d",dist[i]);
    printf("\n");
}

void fordBellmanMatrixFinal(int graph[N][N], int start) {
    int dist[N];
    for(int i=0;i<N;i++) dist[i]=INF;
    dist[start] = 0;

    for(int step=1; step<=N-1; step++){
        for(int u=0; u<N; u++){
            for(int v=0; v<N; v++){
                if(graph[u][v]!=0 && dist[u]!=INF){
                    if(dist[u]+graph[u][v] < dist[v]){
                        dist[v] = dist[u]+graph[u][v];
                    }
                }
            }
        }
    }

    printf("\nИтоговая матрица кратчайших расстояний (Форда–Беллмана) из узла %d ---\n", start+1);
    printf("     "); for(int i=0;i<N;i++) printf("%5d", i+1); printf("\n");
    printf("    "); for(int i=0;i<N;i++) printf("-----"); printf("\n");
    printf("%2d |", start+1);
    printMatrixFB(dist);
}

void printPathFloyd(int parent[N][N], int i, int j) {
    if(parent[i][j]==-1){ 
        printf("%d", i+1); 
        return;
    }
    printPathFloyd(parent,i,parent[i][j]);
    printf(" -> %d", j+1);
}

void floydWarshall(int graph[N][N], int dist[N][N], int parent[N][N]){
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++){
            if(i==j) dist[i][j]=0;
            else if(graph[i][j]!=0) dist[i][j]=graph[i][j];
            else dist[i][j]=INF;
            parent[i][j]=(graph[i][j]!=0)?i:-1;
        }

    for(int k=0;k<N;k++)
        for(int i=0;i<N;i++)
            for(int j=0;j<N;j++)
                if(dist[i][k]+dist[k][j]<dist[i][j]){
                    dist[i][j]=dist[i][k]+dist[k][j];
                    parent[i][j]=parent[k][j];
                }
}

void printFloydMatrix(int dist[N][N]){
    printf("\nМатрица кратчайших расстояний (Флойд–Уоршелл) ---\n");
    printf("     "); for(int i=0;i<N;i++) printf("%5d",i+1); printf("\n");
    for(int i=0;i<N;i++){
        printf("%2d |",i+1);
        for(int j=0;j<N;j++)
            if(dist[i][j]>=INF) printf("%5s","-"); else printf("%5d",dist[i][j]);
        printf("\n");
    }
}

void run_program5(void){
    int graph[N][N] = {0};
    int distFloyd[N][N], parentFloyd[N][N];
    int c; // для очистки буфера

    graph[0][8]=20; graph[0][7]=3; graph[0][6]=1; graph[0][1]=2;
    graph[1][7]=3; graph[1][4]=4; graph[1][2]=5;
    graph[2][3]=6;
    graph[3][8]=6;
    graph[4][6]=6; graph[4][5]=9;
    graph[5][1]=6;
    graph[6][7]=4; graph[6][8]=1;

    int start, end;
    printf("Введите начальный узел (1-%d): ", N);
    scanf("%d",&start);
    
    // Очистка буфера
    while ((c = getchar()) != '\n' && c != EOF);
    
    if(start<1 || start>N){ 
        printf("Неверный узел\n"); 
        return;
    }

    printf("Введите конечный узел (1-%d): ", N);
    scanf("%d",&end);
    
    // Очистка буфера
    while ((c = getchar()) != '\n' && c != EOF);
    
    if(end<1 || end>N){ 
        printf("Неверный узел\n"); 
        return;
    }

    fordBellmanMatrixFinal(graph, start-1);

    floydWarshall(graph, distFloyd, parentFloyd);
    printFloydMatrix(distFloyd);

    if(distFloyd[start-1][end-1]<INF){
        printf("\nФлойд–Уоршелл: путь %d -> %d: ", start, end);
        printPathFloyd(parentFloyd,start-1,end-1);
        printf(" (стоимость %d)\n", distFloyd[start-1][end-1]);
    } else {
        printf("Флойд–Уоршелл: путь недостижим\n");
    }
}