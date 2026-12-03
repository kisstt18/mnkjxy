#include <stdio.h>
#include <stdlib.h>

#define MAXV 20
#define INF  9999

typedef struct {
    char vexs[MAXV];
    int edges[MAXV][MAXV];
    int n,e,kind;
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
    int n, e,kind;
} ALGraph;

void PrintMGraph(MGraph *G) {
    int i, j;
    const char *type;

    switch (G->kind) {
        case 0: type = "无向网"; break;
        case 1: type = "有向网"; break;
        case 2: type = "无向图（无权）"; break;
        default: type = "有向图（无权）"; break;
    }
    printf("  邻接矩阵 —— %s（%d 个顶点，%d 条边）\n", type, G->n, G->e);

    printf("  %-4s", "");
    for (i = 0; i < G->n; i++) printf("%5c", G->vexs[i]);
    printf("\n");

    for (i = 0; i < G->n; i++) {
        printf("  %-4c", G->vexs[i]);
        for (j = 0; j < G->n; j++) {
            if (G->kind >= 2) {

                printf("%5d", (G->edges[i][j] != 0) ? 1 : 0);
            } else {

                if (G->edges[i][j] == INF) printf("   ∞");
                else printf("%5d", G->edges[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void PrintALGraph(ALGraph *G) {
    int i, cnt;
    ArcNode *p;

    printf("  邻接表 —— %s（%d 个顶点，%d 条边）\n",
           G->kind == 0 ? "无向图" : "有向图", G->n, G->e);

    for (i = 0; i < G->n; i++) {
        printf("  [%d]%c  →  ", i, G->adjlist[i].data);
        p = G->adjlist[i].firstarc;
        cnt = 0;
        if (!p) {
            printf("(无邻接点)");
        }
        while (p) {
            printf("%c(%d) ", G->adjlist[p->adjvex].data, p->adjvex);
            cnt++;
            p = p->nextarc;
        }
        printf("     共 %d 个邻接点\n", cnt);
    }
    printf("\n");
}

void BuildUndirectedNet(MGraph *G) {
    int i, j;
    char v[5] = {'A', 'B', 'C', 'D', 'E'};
    int  e[5][5] = {
        {0,   5,   3,   INF, INF},
        {5,   0,   2,   8,   INF},
        {3,   2,   0,   INF, 6  },
        {INF, 8,   INF, 0,   INF},
        {INF, INF, 6,   INF, 0  }
    };
    G->kind = 0; G->n = 5; G->e = 5;
    for (i = 0; i < 5; i++) {
        G->vexs[i] = v[i];
        for (j = 0; j < 5; j++) G->edges[i][j] = e[i][j];
    }
}

void BuildDirectedNet(MGraph *G) {
    int i, j;
    char v[4] = {'A', 'B', 'C', 'D'};
    int  e[4][4] = {
        {0,   4,   6,   INF},
        {INF, 0,   3,   INF},
        {INF, INF, 0,   5  },
        {INF, 2,   INF, 0  }
    };
    G->kind = 1; G->n = 4; G->e = 5;
    for (i = 0; i < 4; i++) {
        G->vexs[i] = v[i];
        for (j = 0; j < 4; j++) G->edges[i][j] = e[i][j];
    }
}

void BuildUndirectedGraph(MGraph *G) {
    int i, j;
    char v[5] = {'A', 'B', 'C', 'D', 'E'};
    int  e[5][5] = {
        {0,1,1,0,0},
        {1,0,1,1,0},
        {1,1,0,0,1},
        {0,1,0,0,0},
        {0,0,1,0,0}
    };
    G->kind = 2; G->n = 5; G->e = 5;
    for (i = 0; i < 5; i++) {
        G->vexs[i] = v[i];
        for (j = 0; j < 5; j++) G->edges[i][j] = e[i][j];
    }
}

void BuildALGraph(ALGraph *G) {
    int i;
    int eu[5] = {0, 0, 1, 1, 2};
    int ev[5] = {1, 2, 2, 3, 4};
    char v[5] = {'A', 'B', 'C', 'D', 'E'};
    ArcNode *p;

    G->kind = 0; G->n = 5; G->e = 5;
    for (i = 0; i < 5; i++) {
        G->adjlist[i].data = v[i];
        G->adjlist[i].firstarc = NULL;
    }
    for (i = 0; i < 5; i++) {
        int u = eu[i], x = ev[i];
        p = (ArcNode *)malloc(sizeof(ArcNode));
        p->adjvex = x; p->weight = 0;
        p->nextarc = G->adjlist[u].firstarc;
        G->adjlist[u].firstarc = p;

        p = (ArcNode *)malloc(sizeof(ArcNode));
        p->adjvex = u; p->weight = 0;
        p->nextarc = G->adjlist[x].firstarc;
        G->adjlist[x].firstarc = p;
    }
}

int main(void) {
    MGraph  un, dn, ug;
    ALGraph al;

    BuildUndirectedNet(&un);
    printf("【3(1) 输出无向网邻接矩阵（带权值）】\n");
    PrintMGraph(&un);

    BuildDirectedNet(&dn);
    printf("【3(1) 输出有向网邻接矩阵（带权值）】\n");
    PrintMGraph(&dn);

    BuildUndirectedGraph(&ug);
    printf("【3(1) 输出无向图邻接矩阵（0/1）】\n");
    PrintMGraph(&ug);

    BuildALGraph(&al);
    printf("【3(2) 输出邻接表】\n");
    PrintALGraph(&al);

    return 0;
}
