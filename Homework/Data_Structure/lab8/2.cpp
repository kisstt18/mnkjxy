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

void PrintMGraph(MGraph *G) {
    int i, j;

    printf("\n邻接矩阵（无向网，%d 个顶点，%d 条边）：\n", G->n, G->e);

    printf("  %-6s", "");
    for (i = 0; i < G->n; i++) printf("%6c", G->vexs[i]);
    printf("\n");

    for (i = 0; i < G->n; i++) {
        printf("  %-6c", G->vexs[i]);
        for (j = 0; j < G->n; j++)
            printf("%6d", G->edges[i][j]);
        printf("\n");
    }
    printf("\n");
}

int main(void) {
    MGraph g;

    CreateMGraph(&g);
    PrintMGraph(&g);

    printf("说明：对角线上为 0，%d 表示两顶点之间不存在边。\n", INF);
    printf("      无向网矩阵应沿对角线对称，可据此验证存储是否正确。\n");

    return 0;
}

