#include <stdio.h>

#define MAXV 20
#define INF  32767

typedef struct {
    char vexs[MAXV];
    int  edges[MAXV][MAXV];
    int  n;
    int  e;
} MGraph;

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

void Prim(MGraph *G, int start) {
    int lowcost[MAXV];
    int closest[MAXV];
    int used[MAXV];
    int i, j, k, min, total;

    for (i = 0; i < G->n; i++) {
        lowcost[i] = G->edges[start][i];
        closest[i] = start;
        used[i] = 0;
    }
    used[start] = 1;
    total = 0;

    printf("Prim 最小生成树边集（从顶点 %c 出发）：\n", G->vexs[start]);

    for (i = 1; i < G->n; i++) {
        min = INF;
        k = -1;
        for (j = 0; j < G->n; j++) {
            if (!used[j] && lowcost[j] < min) {
                min = lowcost[j];
                k = j;
            }
        }

        if (k == -1) {
            printf("图不连通，无法生成完整最小生成树。\n");
            return;
        }

        printf("  %c - %c    权值 %d\n",
               G->vexs[closest[k]], G->vexs[k], lowcost[k]);
        total += lowcost[k];
        used[k] = 1;

        for (j = 0; j < G->n; j++) {
            if (!used[j] && G->edges[k][j] < lowcost[j]) {
                lowcost[j] = G->edges[k][j];
                closest[j] = k;
            }
        }
    }

    printf("Prim 最小生成树总权值 = %d\n", total);
}

int main(void) {
    MGraph g;
    int start;

    CreateMGraph(&g);

    printf("输入 Prim 起点下标（从 0 开始）：");
    scanf("%d", &start);

    Prim(&g, start);

    return 0;
}

