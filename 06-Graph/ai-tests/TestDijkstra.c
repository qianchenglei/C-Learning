//
// 矩阵版 Dijkstra 验收
//
#include "MGraph.h"
#include "TestDijkstra.h"
#include "TestHelper.h"
#include <assert.h>

void DijkstraDirectedSmallTest(void) {
    setbuf(stdout, NULL);

    /* 严蔚敏教材经典有向图（起点 0）：
         0→1(10) 0→4(30) 0→5(100)
         1→2(50) 2→5(10)
         3→2(20) 3→5(60)
         4→3(20) 4→5(60)
       最短距离：0:0  1:10  2:60  3:50  4:30  5:70
       其中 5 走 0→1→2→5 = 10+50+10 = 70（比直达 100、绕 4 的 90 都短） */
    VertexType V[6] = {0, 1, 2, 3, 4, 5};
    Edge E[9] = {
        {0,1,10}, {0,4,30}, {0,5,100},
        {1,2,50}, {2,5,10},
        {3,2,20}, {3,5,60},
        {4,3,20}, {4,5,60}
    };
    RowGraph RG = { V, E, 6, 9 };

    MGraph MG;
    InitMGraph(&MG);
    CreateMGraph(&MG, &RG, 1);   /* 有向 */

    int DistOut[6];
    int ParentOut[6];
    SSSP_MGraph_Dijkstra(&MG, 0, DistOut, ParentOut);

    assert(DistOut[0] == 0);
    assert(DistOut[1] == 10 && ParentOut[1] == 0);
    assert(DistOut[2] == 60 && ParentOut[2] == 1);
    assert(DistOut[3] == 50 && ParentOut[3] == 4);
    assert(DistOut[4] == 30 && ParentOut[4] == 0);
    assert(DistOut[5] == 70 && ParentOut[5] == 2);
    printf("  [D] 有向小图：dist = 0 10 60 50 30 70，到 5 走 0-1-2-5 OK\n");

    DestroyMGraph(&MG);
}

void DijkstraUnreachableTest(void) {
    setbuf(stdout, NULL);

    /* 3 个点，只有 0-1 一条边，顶点 2 完全孤立 → 不可达 */
    VertexType V[3] = {0, 1, 2};
    Edge E[1] = { {0,1,5} };
    RowGraph RG = { V, E, 3, 1 };

    MGraph MG;
    InitMGraph(&MG);
    CreateMGraph(&MG, &RG, 0);

    int DistOut[3];
    int ParentOut[3];
    SSSP_MGraph_Dijkstra(&MG, 0, DistOut, ParentOut);

    assert(DistOut[0] == 0);
    assert(DistOut[1] == 5 && ParentOut[1] == 0);
    assert(DistOut[2] == INF && ParentOut[2] == -1);
    printf("  [D] 孤立点：2 不可达，dist = INF，parent = -1 OK\n");

    DestroyMGraph(&MG);
}

void DijkstraUndirectedTest(void) {
    setbuf(stdout, NULL);

    /* 无向三角：0-1(1) 1-2(2) 0-2(10)
       从 0 到 2 直达要 10，走 0→1→2 只要 3 */
    VertexType V[3] = {0, 1, 2};
    Edge E[3] = {
        {0,1,1}, {1,2,2}, {0,2,10}
    };
    RowGraph RG = { V, E, 3, 3 };

    MGraph MG;
    InitMGraph(&MG);
    CreateMGraph(&MG, &RG, 0);   /* 无向 */

    int DistOut[3];
    int ParentOut[3];
    SSSP_MGraph_Dijkstra(&MG, 0, DistOut, ParentOut);

    assert(DistOut[0] == 0);
    assert(DistOut[1] == 1 && ParentOut[1] == 0);
    assert(DistOut[2] == 3 && ParentOut[2] == 1);
    printf("  [D] 无向图：0→2 走中转 = 3（直达要 10）OK\n");

    DestroyMGraph(&MG);
}

void DijkstraAENetworkTest(void) {
    setbuf(stdout, NULL);

    MGraph MG;
    InitMGraph(&MG);
    CreateMGraph(&MG, &AESource, 0);   /* AE 是无向图 */

    int DistOut[AE_VEX_NUM];
    int ParentOut[AE_VEX_NUM];
    SSSP_MGraph_Dijkstra(&MG, 0, DistOut, ParentOut);

    assert(DistOut[0] == 0);

    /* 手算核对（无向图，从 0 出发）：
       0:0  1:2  2:4  3:5  4:3  5:6  6:8  7:9  8:10  9:7
       10:10  11:7  12:15  13:13  14:11  15:12  16:14  17:16  18:15
       抽查几条：18 = 0-5-15-18 = 6+6+3 = 15
                 13 = 0-9-14-13 = 7+4+2 = 13
                  8 = 0-5-7-8   = 6+3+1 = 10 */
    const int ExpectDist[AE_VEX_NUM] = {
        0, 2, 4, 5, 3, 6, 8, 9, 10, 7,
        10, 7, 15, 13, 11, 12, 14, 16, 15
    };
    for (int Col = 0; Col < AE_VEX_NUM; Col++) {
        assert(DistOut[Col] == ExpectDist[Col]);
    }
    printf("  [D] AE 19 点：从 0 出发最短距离逐点核对，全部一致 OK\n");

    DestroyMGraph(&MG);
}
