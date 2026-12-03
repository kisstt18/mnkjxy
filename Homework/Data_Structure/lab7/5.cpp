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

static int visited[MAXV];

void DFS(ALGraph *G, int v) {
    ArcNode *p;

    visited[v] = 1;
    printf("%c ", G->adjlist[v].data);

    p = G->adjlist[v].firstarc;
    while (p) {
        if (!visited[p->adjvex])
            DFS(G, p->adjvex);
        p = p->nextarc;
    }
}

void DFSTraverse(ALGraph *G) {
    int i;
    for (i = 0; i < G->n; i++) visited[i] = 0;

    printf("深度优先遍历 DFS：");
    for (i = 0; i < G->n; i++)
        if (!visited[i]) DFS(G, i);
    printf("\n");
}

void BFS(ALGraph *G, int v) {
    int queue[MAXV];
    int front = 0, rear = 0;
    int u;
    ArcNode *p;

    visited[v] = 1;
    printf("%c ", G->adjlist[v].data);
    queue[rear++] = v;

    while (front < rear) {
        u = queue[front++];
        p = G->adjlist[u].firstarc;
        while (p) {
            if (!visited[p->adjvex]) {
                visited[p->adjvex] = 1;
                printf("%c ", G->adjlist[p->adjvex].data);
                queue[rear++] = p->adjvex;
            }
            p = p->nextarc;
        }
    }
}

void BFSTraverse(ALGraph *G) {
    int i;
    for (i = 0; i < G->n; i++) visited[i] = 0;

    printf("广度优先遍历 BFS：");
    for (i = 0; i < G->n; i++)
        if (!visited[i]) BFS(G, i);
    printf("\n");
}

void BuildConnectedGraph(ALGraph *G) {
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

void BuildDisconnectedGraph(ALGraph *G) {
    BuildConnectedGraph(G);
    G->n = 6;
    G->adjlist[5].data = 'F';
    G->adjlist[5].firstarc = NULL;
}

int main(void) {
    ALGraph g1, g2;

    printf("====== 题目5：图的搜索功能 =======\n\n");

    BuildConnectedGraph(&g1);
    printf("【连通无向图】顶点 A B C D E，边：AB AC BC BD CE\n");
    printf("邻接表（头插法，顺序与录入相反）：\n");
    {
        int i;
        ArcNode *p;
        for (i = 0; i < g1.n; i++) {
            printf("    %c -> ", g1.adjlist[i].data);
            p = g1.adjlist[i].firstarc;
            while (p) {
                printf("%c ", g1.adjlist[p->adjvex].data);
                p = p->nextarc;
            }
            printf("\n");
        }
    }
    printf("\n");
    DFSTraverse(&g1);
    BFSTraverse(&g1);
    printf("\n");

    BuildDisconnectedGraph(&g2);
    printf("【非连通无向图】在上面基础上增加孤立顶点 F\n");
    DFSTraverse(&g2);
    BFSTraverse(&g2);
    printf("\n");

    printf("说明：两个遍历都从下标 0 的顶点开始，遇到访问标志为 0 的顶点时\n");
    printf("      重新起一个起点，因此能覆盖所有连通分量。\n");

    return 0;
}
