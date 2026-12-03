#include <stdio.h>
#include <stdlib.h>

#define MAXV 20            
#define INF  9999          

typedef struct {
    char  vexs[MAXV];              
    int   edges[MAXV][MAXV];       
    int   n;                      
    int   e;                      
    int   kind;                    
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


void InitMGraph(MGraph *G, int kind) {
    int i, j;
    G->n = 0;
    G->e = 0;
    G->kind = kind;
    for (i = 0; i < MAXV; i++) {
        G->vexs[i] = '\0';
        for (j = 0; j < MAXV; j++)
            G->edges[i][j] = (i == j) ? 0 : INF;
    }
}

void InitALGraph(ALGraph *G, int kind) {
    int i;
    G->n = 0;
    G->e = 0;
    G->kind = kind;
    for (i = 0; i < MAXV; i++) {
        G->adjlist[i].data = '\0';
        G->adjlist[i].firstarc = NULL;
    }
}

int main(void) {
    MGraph  mg;
    ALGraph ag;

    InitMGraph(&mg, 0);            
    InitALGraph(&ag, 0);           

    printf("【邻接矩阵】\n");
    printf("  结构包含：vexs[MAXV] 顶点数组\n");
    printf("            edges[%d][%d] 邻接矩阵\n", MAXV, MAXV);
    printf("            n 顶点数、e 边数、kind 图类型\n");
    printf("  初始化后：n = %d，e = %d，kind = %d（0=无向网）\n",
           mg.n, mg.e, mg.kind);
    printf("  矩阵规模：MAXV×MAXV = %d×%d，无边标记 INF = %d\n\n",
           MAXV, MAXV, INF);

    printf("【邻接表】\n");
    printf("  结构包含：adjlist[MAXV] 顶点表（data + firstarc）\n");
    printf("            边表结点 ArcNode：adjvex、nextarc、weight\n");
    printf("            n 顶点数、e 边数、kind 图类型\n");
    printf("  初始化后：n = %d，e = %d，kind = %d（0=无向图）\n",
           ag.n, ag.e, ag.kind);
    printf("  所有顶点 firstarc 指针均为 NULL（空表）\n\n");

    printf("【结构定义校验】\n");
    printf("  邻接矩阵单条边存储开销：%zu 字节\n",
           sizeof(mg.edges[0][0]));
    printf("  邻接表单个边表结点开销：%zu 字节\n",
           sizeof(ArcNode));
    printf("  MGraph 总大小：%zu 字节，ALGraph 总大小：%zu 字节\n",
           sizeof(MGraph), sizeof(ALGraph));

    return 0;
}
