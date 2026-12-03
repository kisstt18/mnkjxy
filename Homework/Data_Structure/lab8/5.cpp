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

void Prim(MGraph *G, int start, Edge res[], int *cnt, int *total) {
    int lowcost[MAXV];
    int closest[MAXV];
    int used[MAXV];
    int i, j, k, min;

    for (i = 0; i < G->n; i++) {
        lowcost[i] = G->edges[start][i];
        closest[i] = start;
        used[i] = 0;
    }
    used[start] = 1;

    *cnt = 0;
    *total = 0;

    for (i = 1; i < G->n; i++) {
        min = INF;
        k = -1;
        for (j = 0; j < G->n; j++) {
            if (!used[j] && lowcost[j] < min) {
                min = lowcost[j];
                k = j;
            }
        }
        if (k == -1) return;

        res[*cnt].u = closest[k];
        res[*cnt].v = k;
        res[*cnt].w = lowcost[k];
        (*cnt)++;
        *total += lowcost[k];
        used[k] = 1;

        for (j = 0; j < G->n; j++) {
            if (!used[j] && G->edges[k][j] < lowcost[j]) {
                lowcost[j] = G->edges[k][j];
                closest[j] = k;
            }
        }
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

void Kruskal(MGraph *G, Edge res[], int *cnt, int *total) {
    Edge es[MAXE];
    int parent[MAXV];
    int i, j, m;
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

    *cnt = 0;
    *total = 0;

    for (i = 0; i < m && *cnt < G->n - 1; i++) {
        ru = FindRoot(parent, es[i].u);
        rv = FindRoot(parent, es[i].v);
        if (ru != rv) {
            parent[ru] = rv;
            res[*cnt] = es[i];
            (*cnt)++;
            *total += es[i].w;
        }
    }
}

void ShowEdges(MGraph *G, Edge res[], int cnt, int total) {
    int i;
    for (i = 0; i < cnt; i++)
        printf("  %c - %c    权值 %d\n",
               G->vexs[res[i].u], G->vexs[res[i].v], res[i].w);
    printf("  总权值 = %d\n", total);
}

int main(void) {
    MGraph g;
    Edge pr[MAXV], kr[MAXV];
    int pc, kc, pt, kt, start;

    CreateMGraph(&g);

    printf("输入 Prim 起点下标（从 0 开始）：");
    scanf("%d", &start);

    Prim(&g, start, pr, &pc, &pt);
    Kruskal(&g, kr, &kc, &kt);

    printf("\n===== Prim 算法求得的边集 =====\n");
    ShowEdges(&g, pr, pc, pt);

    printf("\n===== Kruskal 算法求得的边集 =====\n");
    ShowEdges(&g, kr, kc, kt);

    printf("\n===== 两种算法结果一致性检验 =====\n");
    printf("  Prim 总权值 = %d，Kruskal 总权值 = %d\n", pt, kt);
    if (pt == kt && pc == kc && pc == g.n - 1)
        printf("  结论：两种算法结果一致，且恰好有 n-1 条边。\n");
    else
        printf("  结论：结果不一致或边数异常，请检查。\n");

    return 0;
}

