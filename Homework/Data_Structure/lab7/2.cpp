#include <stdio.h>
#include <stdlib.h>

#define MAXV 20
#define INF  9999

typedef struct {
    char vexs[MAXV];
    int edges[MAXV][MAXV];
    int n,e;
    int kind;
} MGraph;

typedef struct ArcNode {
    int adjvex,weight;
    struct ArcNode *nextarc;
} ArcNode;

typedef struct VNode {
    char data;
    ArcNode *firstarc;
} VNode, AdjList[MAXV];

typedef struct {
    AdjList adjlist;
    int n,e,kind;
} ALGraph;

void CreateMGraph(MGraph *G, int kind) {
    int i, j, k, u, v, w;

    G->kind = kind;
    printf("  输入顶点数 n 和边数 e：");
    scanf("%d %d", &G->n, &G->e);

    printf("  依次输入 %d 个顶点字符（空格分隔）：", G->n);
    for (i = 0; i < G->n; i++)
        scanf(" %c", &G->vexs[i]);

    for (i = 0; i < G->n; i++)
        for (j = 0; j < G->n; j++)
            G->edges[i][j] = (i == j) ? 0 : INF;

    printf("  依次输入 %d 条边（起点 终点 权值，下标从 0 开始）：\n", G->e);
    for (k = 0; k < G->e; k++) {
        scanf("%d %d %d", &u, &v, &w);
        G->edges[u][v] = w;
        if (kind == 0)
            G->edges[v][u] = w;
    }
}

void CreateALGraph(ALGraph *G) {
    int i,k,u,v;
    ArcNode *p;

    G->kind = 0;
    printf("  输入顶点数 n 和边数 e：");
    scanf("%d %d", &G->n, &G->e);

    printf("  依次输入 %d 个顶点字符（空格分隔）：", G->n);
    for (i = 0; i < G->n; i++) {
        scanf(" %c", &G->adjlist[i].data);
        G->adjlist[i].firstarc = NULL;
    }

    printf("  依次输入 %d 条边（起点 终点，下标从 0 开始）：\n", G->e);
    for (k = 0; k < G->e; k++) {
        scanf("%d %d", &u, &v);

        p = (ArcNode *)malloc(sizeof(ArcNode));
        p->adjvex = v;
        p->weight = 0;
        p->nextarc = G->adjlist[u].firstarc;
        G->adjlist[u].firstarc = p;

        p = (ArcNode *)malloc(sizeof(ArcNode));
        p->adjvex = u;
        p->weight = 0;
        p->nextarc = G->adjlist[v].firstarc;
        G->adjlist[v].firstarc = p;
    }
}

void ShowMGraphBrief(MGraph *G) {
    int i,j;
    printf("    创建结果：n=%d，e=%d\n", G->n, G->e);
    for (i = 0; i < G->n; i++) {
        printf("    ");
        for (j = 0; j < G->n; j++) {
            if (G->edges[i][j] == INF) printf(" ∞");
            else printf("%3d", G->edges[i][j]);
        }
        printf("\n");
    }
}

void ShowALGraphBrief(ALGraph *G) {
    int i;
    ArcNode *p;
    printf("    创建结果：n=%d，e=%d\n", G->n, G->e);
    for (i = 0; i < G->n; i++) {
        printf("    %c -> ", G->adjlist[i].data);
        p = G->adjlist[i].firstarc;
        if (!p) printf("(空)");
        while (p) {
            printf("%c ", G->adjlist[p->adjvex].data);
            p = p->nextarc;
        }
        printf("\n");
    }
}

int main(void) {
    MGraph uw,dw;
    ALGraph ug;

    printf("【2(1) 无向网 邻接矩阵创建】\n");
    CreateMGraph(&uw, 0);
    ShowMGraphBrief(&uw);
    printf("\n");

    printf("【2(1) 有向网 邻接矩阵创建】\n");
    CreateMGraph(&dw, 1);
    ShowMGraphBrief(&dw);
    printf("\n");

    printf("【2(2) 无向图 邻接表创建】\n");
    CreateALGraph(&ug);
    ShowALGraphBrief(&ug);
    printf("\n");

    printf("三张图创建完成。\n");
    return 0;
}
