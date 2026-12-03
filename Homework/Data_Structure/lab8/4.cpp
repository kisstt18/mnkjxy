#include <stdio.h>
#include <stdlib.h>

#define MAXV 20
#define MAXE 200
#define INF  32767

typedef struct {
    char vexs[MAXV];
    int  edges[MAXV][MAXV];
    int  n;
    int  e;
} MGraph;

typedef struct {
    int u;
    int v;
    int w;
} Edge;

void CreateMGraph(MGraph *G) {
    int i, j, k, u, v, w;

    printf("输入顶点数 n 和边数 e：");
    scanf("%d %d", &G->n, &G->e);

    printf("依次输入 %d 个顶点字符（空格分隔）：", G->n);
    for (i = 0; i < G->n; i++)
        scanf(" %c", &G->vexs[i]);

    for (i = 0; i < G->n; i++)
        for (j = 0; j < G->n; j++) {
            if (i == j) G->edges[i][j] = 0;
            else        G->edges[i][j] = INF;
        }

    printf("依次输入 %d 条边（起点 终点 权值，下标从 0 开始）：\n", G->e);
    for (k = 0; k < G->e; k++) {
        scanf("%d %d %d", &u, &v, &w);
        G->edges[u][v] = w;
        G->edges[v][u] = w;
    }
}

int CmpEdge(const void *a, const void *b) {
    return ((Edge *)a)->w - ((Edge *)b)->w;
}

int FindRoot(int *parent, int x) {
    while (parent[x] != x)
        x = parent[x];
    return x;
}

void Kruskal(MGraph *G) {
    Edge es[MAXE];
    int parent[MAXV];
    int i, j, m, chosen, total;
    int ru, rv;

    m = 0;
    for (i = 0; i < G->n; i++)
        for (j = i + 1; j < G->n; j++)
            if (G->edges[i][j] != INF) {
                es[m].u = i;
                es[m].v = j;
                es[m].w = G->edges[i][j];
                m++;
            }

    qsort(es, m, sizeof(Edge), CmpEdge);

    for (i = 0; i < G->n; i++)
        parent[i] = i;

    printf("Kruskal 最小生成树边集（按权值从小到大考察）：\n");

    chosen = 0;
    total = 0;
    for (i = 0; i < m && chosen < G->n - 1; i++) {
        ru = FindRoot(parent, es[i].u);
        rv = FindRoot(parent, es[i].v);
        if (ru != rv) {
            parent[ru] = rv;
            printf("  %c - %c    权值 %d\n",
                   G->vexs[es[i].u], G->vexs[es[i].v], es[i].w);
            total += es[i].w;
            chosen++;
        }
    }

    if (chosen < G->n - 1)
        printf("图不连通，无法生成完整最小生成树。\n");
    else
        printf("Kruskal 最小生成树总权值 = %d\n", total);
}

int main(void) {
    MGraph g;

    CreateMGraph(&g);
    Kruskal(&g);

    return 0;
}

