//
// AOE 关键路径（CriticalPath）验收
//
/* CriticalPath 的返回值是总工期，路径是通过 printf 打出来的，
 * 所以测试要先把 stdout 截下来，再解析成 Id 序列。
 *
 * 每条断言分三层：
 *   ① 总工期 == 手算值
 *   ② 打印出来的路径真的是一条链（相邻两点之间必须有边），且边权之和 == 总工期
 *   ③ 用独立的暴搜（暴力枚举所有路径求最长）交叉验证工期
 * 第 ② 层是关键：光对工期不够，工期对而路径乱指一样是错的。
 */
#include "ALGraph.h"
#include "TestAOE.h"
#include <assert.h>
#include <unistd.h>

/* ============ stdout 截获 ============ */
static FILE *g_CaptureFile   = NULL;
static int   g_SavedStdoutFd = -1;

static void CaptureBegin(void) {
    fflush(stdout);
    g_SavedStdoutFd = dup(fileno(stdout));
    assert(g_SavedStdoutFd >= 0);
    g_CaptureFile = tmpfile();
    assert(g_CaptureFile != NULL);
    dup2(fileno(g_CaptureFile), fileno(stdout));
}

static void CaptureEnd(char *Buffer, int BufferSize) {
    fflush(stdout);
    dup2(g_SavedStdoutFd, fileno(stdout));
    close(g_SavedStdoutFd);
    g_SavedStdoutFd = -1;
    rewind(g_CaptureFile);
    int BytesRead = (int) fread(Buffer, 1, BufferSize - 1, g_CaptureFile);
    Buffer[BytesRead] = '\0';
    fclose(g_CaptureFile);
    g_CaptureFile = NULL;
}

/* 跑一次 CriticalPath，顺手把它打印的内容捞回 Buffer */
static int RunCapture(ALGraph *ALG, char *Buffer, int BufferSize) {
    CaptureBegin();
    int Duration = CriticalPath(ALG);
    CaptureEnd(Buffer, BufferSize);
    return Duration;
}

/* ============ 解析 / 校验 ============ */
/* 从 "0 -> 2 -> 3" 里把所有数字抠出来，返回个数 */
static int ParseIdSequence(const char *Text, int *Ids, int IdCap) {
    int Count = 0;
    const char *Cursor = Text;
    while (*Cursor != '\0') {
        if (*Cursor >= '0' && *Cursor <= '9') {
            int Value = 0;
            while (*Cursor >= '0' && *Cursor <= '9') {
                Value = Value * 10 + (*Cursor - '0');
                Cursor++;
            }
            assert(Count < IdCap);
            Ids[Count++] = Value;
        } else {
            Cursor++;
        }
    }
    return Count;
}

static int EdgeWeightBetween(const Edge *EdgeList, int EdgeCount, int U, int V, bool *Found) {
    for (int k = 0; k < EdgeCount; k++) {
        if (EdgeList[k].U == U && EdgeList[k].V == V) {
            *Found = true;
            return EdgeList[k].Weight;
        }
    }
    *Found = false;
    return 0;
}

/* 路径边权之和。同时断言每一对相邻顶点之间真的有边：
 * 没有边就说明路径是"按时间排出来的假链"，多条关键路径时会踩到。 */
static int SumPathWeight(const int *Path, int PathLen, const Edge *EdgeList, int EdgeCount) {
    int Total = 0;
    for (int i = 0; i + 1 < PathLen; i++) {
        bool Found = false;
        int Weight = EdgeWeightBetween(EdgeList, EdgeCount, Path[i], Path[i + 1], &Found);
        assert(Found);
        Total += Weight;
    }
    return Total;
}

/* 独立的暴搜参照：枚举所有起点出发的所有路径，求最大边权和。
 * 只在 DAG 上调用（有环会无限递归）。 */
static int LongestFrom(VertexNode *Cur) {
    int Best = 0;
    for (EdgeNode *e = Cur->FirstEdge; e != NULL; e = e->NextEdge) {
        int ThroughThisEdge = e->ActivityDuration + LongestFrom(e->ToVertex);
        if (ThroughThisEdge > Best) { Best = ThroughThisEdge; }
    }
    return Best;
}

static int ReferenceLongestPath(ALGraph *ALG) {
    int Best = 0;
    for (VertexNode *V = ALG->Head->NextVertex; V != NULL; V = V->NextVertex) {
        int FromThisVertex = LongestFrom(V);
        if (FromThisVertex > Best) { Best = FromThisVertex; }
    }
    return Best;
}

/* 建图 + 跑 + 全套校验，各用例共用 */
static void AssertAoe(ALGraph *ALG, const Edge *EdgeList, int EdgeCount,
                      int ExpectDuration, const int *ExpectPath, int ExpectPathLen,
                      const char *CaseName) {
    char Printed[512];
    int Duration = RunCapture(ALG, Printed, (int) sizeof(Printed));

    assert(Duration == ExpectDuration);
    assert(ReferenceLongestPath(ALG) == ExpectDuration);

    int Path[64];
    int PathLen = ParseIdSequence(Printed, Path, 64);
    assert(PathLen == ExpectPathLen);
    for (int i = 0; i < ExpectPathLen; i++) { assert(Path[i] == ExpectPath[i]); }

    /* 相邻必须有边，且边权之和恰好等于工期 —— 这才能证明它是真路径 */
    assert(SumPathWeight(Path, PathLen, EdgeList, EdgeCount) == ExpectDuration);

    printf("  [T] %s：工期 %d，路径", CaseName, Duration);
    for (int i = 0; i < PathLen; i++) {
        printf(" %d", Path[i]);
        if (i < PathLen - 1) { printf("->"); }
    }
    printf("\n");
}

/* ============ 用例 ============ */

/* 教材经典六节点 AOE：
 *   0→1(3)  0→2(2)  1→3(2)  1→4(3)  2→3(4)  2→5(3)  3→4(2)  4→5(1)
 * ve: 0,3,2,6,8,9      vl: 0,4,2,6,8,9
 * 关键顶点：0 2 3 4 5（1 有 1 天余量）
 * 关键路径：0→2→3→4→5 = 2+4+2+1 = 9 */
void AoeClassicSixNodeTest(void) {
    VertexType V[6] = {10, 20, 30, 40, 50, 60};
    Edge E[8] = {
        {0,1,3}, {0,2,2}, {1,3,2}, {1,4,3},
        {2,3,4}, {2,5,3}, {3,4,2}, {4,5,1}
    };
    RowGraph src = { V, E, 6, 8 };

    ALGraph ALG;
    InitALGraph(&ALG, 1);
    CreateALGraph(&ALG, &src, 1);

    int ExpectPath[5] = {0, 2, 3, 4, 5};
    AssertAoe(&ALG, E, 8, 9, ExpectPath, 5, "六节点经典图");
}

/* 同一张图，只把 0→1 从 3 抬到 5 —— 关键路径整条换线：
 *   0→1→3→4→5 = 5+2+2+1 = 10
 * 工期从 9 变 10，关键顶点从 {0,2,3,4,5} 变成 {0,1,3,4,5}
 * 这一条专抓「正推取小/写错数组」——错了工期还是 9，不会报错但答案是错的。 */
void AoeHeavyEdgeFlipsPathTest(void) {
    VertexType V[6] = {10, 20, 30, 40, 50, 60};
    Edge E[8] = {
        {0,1,5}, {0,2,2}, {1,3,2}, {1,4,3},
        {2,3,4}, {2,5,3}, {3,4,2}, {4,5,1}
    };
    RowGraph src = { V, E, 6, 8 };

    ALGraph ALG;
    InitALGraph(&ALG, 1);
    CreateALGraph(&ALG, &src, 1);

    int ExpectPath[5] = {0, 1, 3, 4, 5};
    AssertAoe(&ALG, E, 8, 10, ExpectPath, 5, "抬权后关键路径换线");
}

/* 链式 0→1→2→3，权重 1 2 3：唯一路径，全部节点都是关键顶点 */
void AoeChainTest(void) {
    VertexType V[4] = {10, 20, 30, 40};
    Edge E[3] = {{0,1,1}, {1,2,2}, {2,3,3}};
    RowGraph src = { V, E, 4, 3 };

    ALGraph ALG;
    InitALGraph(&ALG, 1);
    CreateALGraph(&ALG, &src, 1);

    int ExpectPath[4] = {0, 1, 2, 3};
    AssertAoe(&ALG, E, 3, 6, ExpectPath, 4, "链式唯一路径");
}

/* 双源汇合：0→2(5)、1→2(3)
 * 1 的 ve=0 但 vl=2，有 2 的余量，不进关键路径 */
void AoeMultiSourceMergeTest(void) {
    VertexType V[3] = {10, 20, 30};
    Edge E[2] = {{0,2,5}, {1,2,3}};
    RowGraph src = { V, E, 3, 2 };

    ALGraph ALG;
    InitALGraph(&ALG, 1);
    CreateALGraph(&ALG, &src, 1);

    int ExpectPath[2] = {0, 2};
    AssertAoe(&ALG, E, 2, 5, ExpectPath, 2, "双源汇合");
}

/* 双汇点：0→1(2)、0→2(5)
 * 工期取的是汇点 2，不是拓扑序里排最后的那个 ——
 * 直接拿 Order[VexNum-1] 的 Earliest 当工期，在这个图上就可能拿到 2。 */
void AoeMultiSinkTest(void) {
    VertexType V[3] = {10, 20, 30};
    Edge E[2] = {{0,1,2}, {0,2,5}};
    RowGraph src = { V, E, 3, 2 };

    ALGraph ALG;
    InitALGraph(&ALG, 1);
    CreateALGraph(&ALG, &src, 1);

    int ExpectPath[2] = {0, 2};
    AssertAoe(&ALG, E, 2, 5, ExpectPath, 2, "双汇点取最大值");
}

/* 单顶点无边：工期 0，路径就是它自己 */
void AoeSingleVertexTest(void) {
    VertexType V[1] = {10};
    RowGraph src = { V, NULL, 1, 0 };

    ALGraph ALG;
    InitALGraph(&ALG, 1);
    CreateALGraph(&ALG, &src, 1);

    int ExpectPath[1] = {0};
    AssertAoe(&ALG, NULL, 0, 0, ExpectPath, 1, "单顶点");
}

/* 有环：TopoSort 返回 false，CriticalPath 必须报错而不是死算 */
void AoeCycleTest(void) {
    VertexType V[3] = {10, 20, 30};
    Edge E[3] = {{0,1,1}, {1,2,1}, {2,0,1}};
    RowGraph src = { V, E, 3, 3 };

    ALGraph ALG;
    InitALGraph(&ALG, 1);
    CreateALGraph(&ALG, &src, 1);

    char Printed[256];
    int Duration = RunCapture(&ALG, Printed, (int) sizeof(Printed));

    assert(Duration == -1);
    assert(Printed[0] == '\0');          /* 报错路径不该打印任何路径 */

    printf("  [T] 有环被检出，返回 -1 OK\n");
}

/* 无向图直接拒绝：AOE 只对 AOV/AOE 有向网成立 */
void AoeUndirectedRejectTest(void) {
    VertexType V[3] = {10, 20, 30};
    Edge E[2] = {{0,1,1}, {1,2,1}};
    RowGraph src = { V, E, 3, 2 };

    ALGraph ALG;
    InitALGraph(&ALG, 0);
    CreateALGraph(&ALG, &src, 0);

    char Printed[256];
    int Duration = RunCapture(&ALG, Printed, (int) sizeof(Printed));

    assert(ALG.Directed == 0);
    assert(Duration == -1);

    printf("  [T] 无向图被拒绝，返回 -1 OK\n");
}

/* 只读：同一张图连跑两次，工期和打印内容必须一模一样，
 * 顶点数边数一个都不许变（Earliest/Latest/Order 都是函数内临时数组）。 */
void AoeReadOnlyTest(void) {
    VertexType V[6] = {10, 20, 30, 40, 50, 60};
    Edge E[8] = {
        {0,1,3}, {0,2,2}, {1,3,2}, {1,4,3},
        {2,3,4}, {2,5,3}, {3,4,2}, {4,5,1}
    };
    RowGraph src = { V, E, 6, 8 };

    ALGraph ALG;
    InitALGraph(&ALG, 1);
    CreateALGraph(&ALG, &src, 1);

    char First[256];
    char Second[256];
    int DurationFirst  = RunCapture(&ALG, First,  (int) sizeof(First));
    int DurationSecond = RunCapture(&ALG, Second, (int) sizeof(Second));

    assert(DurationFirst == DurationSecond);
    assert(First[0] != '\0');
    for (int i = 0; First[i] != '\0' || Second[i] != '\0'; i++) {
        assert(First[i] == Second[i]);
    }
    assert(ALG.VexNum == 6 && ALG.EdgeNum == 8);

    printf("  [T] 图未被修改，两次调用结果一致 OK\n");
}
