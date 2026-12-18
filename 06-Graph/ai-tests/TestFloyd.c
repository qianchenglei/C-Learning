//
// 矩阵版 Floyd 验收
//
#include "MGraph.h"
#include "TestFloyd.h"
#include "TestHelper.h"
#include <assert.h>
#include <unistd.h>

void FloydSmallGraphTest(void) {
    setbuf(stdout, NULL);

    /* 无向：0-1(1) 1-2(2) 2-3(3) 0-3(10)
       手算：0→1=1，0→2=3，0→3=6（直达要 10），1→3=5 */
    VertexType V[4] = {0, 1, 2, 3};
    Edge E[4] = {
        {0,1,1}, {1,2,2}, {2,3,3}, {0,3,10}
    };
    RowGraph RG = { V, E, 4, 4 };

    MGraph MG;
    InitMGraph(&MG);
    CreateMGraph(&MG, &RG, 0);

    int DistOut[16];
    APSP_MGraph_Floyd(&MG, DistOut, NULL);

    assert(DistOut[0*4+0] == 0);
    assert(DistOut[0*4+1] == 1);
    assert(DistOut[0*4+2] == 3);
    assert(DistOut[0*4+3] == 6);     /* 走 0-1-2-3，比直达 10 短 */
    assert(DistOut[1*4+3] == 5);
    assert(DistOut[3*4+0] == 6);     /* 无向图必须对称 */
    assert(DistOut[2*4+0] == 3);
    printf("  [F] 4 点无向：0→3 = 6（直达 10），矩阵对称 OK\n");

    DestroyMGraph(&MG);
}

void FloydDirectedAsymmetryTest(void) {
    setbuf(stdout, NULL);

    /* 有向：0→1(1) 1→2(2) 0→2(10)
       正向可达，反向必须 INF —— 这是 Floyd 和 Dijkstra 都容易写错的地方 */
    VertexType V[3] = {0, 1, 2};
    Edge E[3] = {
        {0,1,1}, {1,2,2}, {0,2,10}
    };
    RowGraph RG = { V, E, 3, 3 };

    MGraph MG;
    InitMGraph(&MG);
    CreateMGraph(&MG, &RG, 1);

    int DistOut[9];
    APSP_MGraph_Floyd(&MG, DistOut, NULL);

    assert(DistOut[0*3+1] == 1);
    assert(DistOut[0*3+2] == 3);     /* 走 0→1→2，比直达 10 短 */
    assert(DistOut[1*3+0] == INF);   /* 反向：没有边，必须 INF */
    assert(DistOut[2*3+0] == INF);
    assert(DistOut[2*3+1] == INF);
    printf("  [F] 有向：0→2 = 3，反向三个格子全 INF OK\n");

    DestroyMGraph(&MG);
}

void FloydUnreachableTest(void) {
    setbuf(stdout, NULL);

    /* 0-1(5)，顶点 2 完全孤立 */
    VertexType V[3] = {0, 1, 2};
    Edge E[1] = { {0,1,5} };
    RowGraph RG = { V, E, 3, 1 };

    MGraph MG;
    InitMGraph(&MG);
    CreateMGraph(&MG, &RG, 0);

    int DistOut[9];
    APSP_MGraph_Floyd(&MG, DistOut, NULL);

    assert(DistOut[0*3+1] == 5);
    assert(DistOut[0*3+2] == INF);
    assert(DistOut[2*3+0] == INF);
    assert(DistOut[2*3+2] == 0);     /* 对角线永远是 0，孤立的点也是 */
    printf("  [F] 孤立点：不可达 = INF，对角线 = 0 OK\n");

    DestroyMGraph(&MG);
}

void FloydPathReconstructTest(void) {
    setbuf(stdout, NULL);

    /* 0-1(1) 1-2(1) 0-2(5)：0→2 应该走 0-1-2，而不是直达 */
    VertexType V[3] = {0, 1, 2};
    Edge E[3] = {
        {0,1,1}, {1,2,1}, {0,2,5}
    };
    RowGraph RG = { V, E, 3, 3 };

    MGraph MG;
    InitMGraph(&MG);
    CreateMGraph(&MG, &RG, 0);

    int DistOut[9];
    int PathOut[9];
    APSP_MGraph_Floyd(&MG, DistOut, PathOut);

    assert(DistOut[0*3+2] == 2);
    assert(PathOut[0*3+2] == 1);     /* 0→2 路径上，2 的前驱是 1 */

    /* 手动从终点往回追，看能不能走回起点 */
    int WalkIdx   = 2;
    int HopCount  = 0;
    while (WalkIdx != 0 && HopCount < 10) {
        WalkIdx = PathOut[0*3 + WalkIdx];
        HopCount++;
    }
    assert(WalkIdx == 0);
    assert(HopCount == 2);           /* 0→1→2，两跳 */
    printf("  [F] 路径还原：0→2 追回 0-1-2，共 2 跳 OK\n");

    DestroyMGraph(&MG);
}

void FloydMatchesDijkstraTest(void) {
    setbuf(stdout, NULL);

    MGraph MG;
    InitMGraph(&MG);
    CreateMGraph(&MG, &AESource, 0);

    int IdCap   = MG.IdCap;
    int CellNum = IdCap * IdCap;
    int *FloydDist = (int *)malloc(sizeof(int) * CellNum);
    APSP_MGraph_Floyd(&MG, FloydDist, NULL);

    /* Dijkstra 每个源都会刷一段屏，这里临时静音，比完再恢复 */
    int SavedStdoutFd = dup(fileno(stdout));
    freopen("/dev/null", "w", stdout);

    int MismatchCount = 0;
    for (int SourceIdx = 0; SourceIdx < IdCap; SourceIdx++) {
        int DijkstraDist[AE_VEX_NUM];
        SSSP_MGraph_Dijkstra(&MG, MG.Vex[SourceIdx], DijkstraDist, NULL);
        for (int ToIdx = 0; ToIdx < IdCap; ToIdx++) {
            if (FloydDist[SourceIdx * IdCap + ToIdx] != DijkstraDist[ToIdx]) {
                MismatchCount++;
            }
        }
    }

    fflush(stdout);
    dup2(SavedStdoutFd, fileno(stdout));
    close(SavedStdoutFd);

    assert(MismatchCount == 0);
    printf("  [F] 与 Dijkstra 交叉验证：19 源 × 19 终点 = 361 格全一致 OK\n");

    free(FloydDist);
    DestroyMGraph(&MG);
}
