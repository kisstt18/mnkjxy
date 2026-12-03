#include <stdio.h>

#define MAXV 20
#define INF  32767

typedef struct {
    char vexs[MAXV];
    int edges[MAXV][MAXV];
    int n,e;
} MGraph;

void InitMGraph(MGraph *G) {
    int i, j;
    G->n = 0;
    G->e = 0;
    for (i = 0; i < MAXV; i++) {
        G->vexs[i] = '\0';
        for (j = 0; j < MAXV; j++) {
            if (i == j) G->edges[i][j] = 0;
            else        G->edges[i][j] = INF;
        }
    }
}

int main(void) {
    MGraph g;
    int i, j, ok;
    InitMGraph(&g);
    
    printf("结构体字段：vexs[%d] 顶点表、edges[%d][%d] 邻接矩阵、n 顶点数、e 边数\n",
           MAXV, MAXV, MAXV);
    printf("无边标记 INF = %d，对角线元素置 0\n\n", INF);

    printf("初始化结果：n = %d，e = %d\n", g.n, g.e);

    ok = 1;
    for (i = 0; i < MAXV; i++)
        for (j = 0; j < MAXV; j++) {
            int want = (i == j) ? 0 : INF;
            if (g.edges[i][j] != want) ok = 0;
        }
    printf("对角线为 0、非对角线为 INF：%s\n", ok ? "是（正确）" : "否（错误）");

    printf("\n矩阵前 6 行 6 列预览：\n");
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 6; j++)
            printf("%6d", g.edges[i][j]);
        printf("\n");
    }

    return 0;
}
