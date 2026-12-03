#include <stdio.h>
#include <stdlib.h>

#define MAXV 20
#define INF  9999

typedef struct {
    char  vexs[MAXV];
    int   edges[MAXV][MAXV];
    int   n, e;
    int   kind;
} MGraph;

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

int DegreeMat(MGraph *G, int v) {
    int j, d = 0;
    for (j = 0; j < G->n; j++)
        if (G->edges[v][j] != 0) d++;
    return d;
}

int OutDegreeMat(MGraph *G, int v) {
    int j, d = 0;
    for (j = 0; j < G->n; j++)
        if (G->edges[v][j] != 0) d++;
    return d;
}

int InDegreeMat(MGraph *G, int v) {
    int i, d = 0;
    for (i = 0; i < G->n; i++)
        if (G->edges[i][v] != 0) d++;
    return d;
}

int DegreeAL(ALGraph *G, int v) {
    ArcNode *p = G->adjlist[v].firstarc;
    int d = 0;
    while (p) { d++; p = p->nextarc; }
    return d;
}

int OutDegreeAL(ALGraph *G, int v) {
    ArcNode *p = G->adjlist[v].firstarc;
    int d = 0;
    while (p) { d++; p = p->nextarc; }
    return d;
}

int InDegreeAL(ALGraph *G, int v) {
    int i, d = 0;
    ArcNode *p;
    for (i = 0; i < G->n; i++) {
        p = G->adjlist[i].firstarc;
        while (p) {
            if (p->adjvex == v) d++;
            p = p->nextarc;
        }
    }
    return d;
}

void NeighborsMat(MGraph *G, int v) {
    int j, first = 1;
    printf("顶点 %c 的邻接点：", G->vexs[v]);
    for (j = 0; j < G->n; j++) {
        if (G->edges[v][j] != 0) {
            printf("%s%c", first ? "" : "、", G->vexs[j]);
            first = 0;
        }
    }
    if (first) printf("无");
    printf("\n");
}

void NeighborsAL(ALGraph *G, int v) {
    ArcNode *p = G->adjlist[v].firstarc;
    int first = 1;
    printf("顶点 %c 的邻接点：", G->adjlist[v].data);
    if (!p) printf("无");
    while (p) {
        printf("%s%c", first ? "" : "、", G->adjlist[p->adjvex].data);
        first = 0;
        p = p->nextarc;
    }
    printf("\n");
}

void BuildUG_Mat(MGraph *G) {
    int i, j;
    char v[5] = {'A', 'B', 'C', 'D', 'E'};
    int  e[5][5] = {
        {0,1,1,0,0},
        {1,0,1,1,0},
        {1,1,0,0,1},
        {0,1,0,0,0},
        {0,0,1,0,0}
    };
    G->kind = 0; G->n = 5; G->e = 5;
    for (i = 0; i < 5; i++) {
        G->vexs[i] = v[i];
        for (j = 0; j < 5; j++) G->edges[i][j] = e[i][j];
    }
}

void BuildDG_Mat(MGraph *G) {
    int i, j;
    char v[4] = {'A', 'B', 'C', 'D'};
    int  e[4][4] = {
        {0,1,1,0},
        {0,0,1,0},
        {0,0,0,1},
        {0,1,0,0}
    };
    G->kind = 1; G->n = 4; G->e = 5;
    for (i = 0; i < 4; i++) {
        G->vexs[i] = v[i];
        for (j = 0; j < 4; j++) G->edges[i][j] = e[i][j];
    }
}

void BuildUG_AL(ALGraph *G) {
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
        p->adjvex = x; p->nextarc = G->adjlist[u].firstarc;
        G->adjlist[u].firstarc = p;
        p = (ArcNode *)malloc(sizeof(ArcNode));
        p->adjvex = u; p->nextarc = G->adjlist[x].firstarc;
        G->adjlist[x].firstarc = p;
    }
}

void BuildDG_AL(ALGraph *G) {
    int i;
    int eu[5] = {0, 0, 1, 2, 3};
    int ev[5] = {1, 2, 2, 3, 1};
    char v[4] = {'A', 'B', 'C', 'D'};
    ArcNode *p;
    G->kind = 1; G->n = 4; G->e = 5;
    for (i = 0; i < 4; i++) {
        G->adjlist[i].data = v[i];
        G->adjlist[i].firstarc = NULL;
    }
    for (i = 0; i < 5; i++) {
        int u = eu[i], x = ev[i];
        p = (ArcNode *)malloc(sizeof(ArcNode));
        p->adjvex = x; p->nextarc = G->adjlist[u].firstarc;
        G->adjlist[u].firstarc = p;
    }
}

int main(void) {
    MGraph  ugm, dgm;
    ALGraph uga, dga;
    int i;

    printf("====== 题目4：基础查询功能 =======\n\n");

    BuildUG_Mat(&ugm);
    BuildUG_AL(&uga);

    printf("【无向图 A B C D E】边：AB AC BC BD CE\n\n");

    printf("4(1) 各顶点的度（邻接矩阵）：\n");
    for (i = 0; i < ugm.n; i++)
        printf("    顶点 %c 的度 = %d\n", ugm.vexs[i], DegreeMat(&ugm, i));
    printf("\n");

    printf("4(1) 各顶点的度（邻接表）：\n");
    for (i = 0; i < uga.n; i++)
        printf("    顶点 %c 的度 = %d\n", uga.adjlist[i].data, DegreeAL(&uga, i));
    printf("\n");

    printf("4(2) 查询所有邻接点（邻接矩阵）：\n");
    for (i = 0; i < ugm.n; i++) {
        printf("    ");
        NeighborsMat(&ugm, i);
    }
    printf("\n");

    printf("4(2) 查询所有邻接点（邻接表）：\n");
    for (i = 0; i < uga.n; i++) {
        printf("    ");
        NeighborsAL(&uga, i);
    }
    printf("\n");

    BuildDG_Mat(&dgm);
    BuildDG_AL(&dga);

    printf("【有向图 A B C D】边：A→B A→C B→C C→D D→B\n\n");

    printf("4(1) 各顶点的出度 / 入度（邻接矩阵）：\n");
    for (i = 0; i < dgm.n; i++)
        printf("    顶点 %c：出度 = %d，入度 = %d\n",
               dgm.vexs[i], OutDegreeMat(&dgm, i), InDegreeMat(&dgm, i));
    printf("\n");

    printf("4(1) 各顶点的出度 / 入度（邻接表）：\n");
    for (i = 0; i < dga.n; i++)
        printf("    顶点 %c：出度 = %d，入度 = %d\n",
               dga.adjlist[i].data, OutDegreeAL(&dga, i), InDegreeAL(&dga, i));
    printf("\n");

    printf("4(2) 查询所有邻接点（矩阵与邻接表结果一致）：\n");
    for (i = 0; i < dgm.n; i++) {
        printf("    矩阵：");
        NeighborsMat(&dgm, i);
        printf("    邻接表：");
        NeighborsAL(&dga, i);
    }

    return 0;
}
