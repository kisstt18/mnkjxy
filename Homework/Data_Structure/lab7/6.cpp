#include <stdio.h>
#include <stdlib.h>

#define MAXV 20

typedef struct ArcNode {
    int             adjvex;
    struct ArcNode *nextarc;
    int             weight;
} ArcNode;

typedef struct VNode {
    char     data;
    ArcNode *firstarc;
} VNode, AdjList[MAXV];

typedef struct {
    AdjList adjlist;
    int     n, e;
    int     kind;
} ALGraph;

void CreateInvALGraph(ALGraph *G) {
    int i, k, u, v, w;
    ArcNode *p;

    G->kind = 1;
    printf("  输入顶点数 n 和边数 e：");
    scanf("%d %d", &G->n, &G->e);

    printf("  依次输入 %d 个顶点字符（空格分隔）：", G->n);
    for (i = 0; i < G->n; i++) {
        scanf(" %c", &G->adjlist[i].data);
        G->adjlist[i].firstarc = NULL;
    }

    printf("  依次输入 %d 条弧（起点 终点 权值，下标从 0 开始）：\n", G->e);
    for (k = 0; k < G->e; k++) {
        scanf("%d %d %d", &u, &v, &w);

        p = (ArcNode *)malloc(sizeof(ArcNode));
        p->adjvex = u;
        p->weight = w;
        p->nextarc = G->adjlist[v].firstarc;
        G->adjlist[v].firstarc = p;
    }
}

void PrintInvALGraph(ALGraph *G) {
    int i, cnt;
    ArcNode *p;

    printf("  逆邻接表 —— 有向图（%d 个顶点，%d 条弧）\n", G->n, G->e);

    for (i = 0; i < G->n; i++) {
        printf("  [%d]%c  <-  ", i, G->adjlist[i].data);
        p = G->adjlist[i].firstarc;
        cnt = 0;
        if (!p) printf("(无入边)");
        while (p) {
            printf("%c(%d) ", G->adjlist[p->adjvex].data, p->adjvex);
            cnt++;
            p = p->nextarc;
        }
        printf("     入度 = %d\n", cnt);
    }
    printf("\n");
}

void PrintEdgeTable(ALGraph *G) {
    int i;
    ArcNode *p;

    printf("  入边明细（弧头 <- 弧尾）：\n");
    for (i = 0; i < G->n; i++) {
        p = G->adjlist[i].firstarc;
        while (p) {
            printf("    %c <- %c    权值 = %d\n",
                   G->adjlist[i].data, G->adjlist[p->adjvex].data, p->weight);
            p = p->nextarc;
        }
    }
    printf("\n");
}

int main(void) {
    ALGraph g;

    CreateInvALGraph(&g);
    printf("\n");

    PrintInvALGraph(&g);
    PrintEdgeTable(&g);

    return 0;
}
