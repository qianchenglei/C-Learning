//
// 矩阵版 Dijkstra 验收
//   ① 有向小图：经典 6 点样例，逐点核对 dist 与 parent
//   ② 孤立点：不可达点 dist = INF、parent = -1
//   ③ 无向图：Dijkstra 同样适用，验证走中转更短的情况
//   ④ AE 实机网络：19 点无向图，从 0 出发核对若干点的最短距离
//
#ifndef C_LEARNING_TESTDIJKSTRA_H
#define C_LEARNING_TESTDIJKSTRA_H

void DijkstraDirectedSmallTest(void);
void DijkstraUnreachableTest(void);
void DijkstraUndirectedTest(void);
void DijkstraAENetworkTest(void);

#endif //C_LEARNING_TESTDIJKSTRA_H
