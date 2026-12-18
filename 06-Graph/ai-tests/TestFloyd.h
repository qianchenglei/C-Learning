//
// 矩阵版 Floyd 验收
//   ① 无向小图：手算逐格核对 + 对称性
//   ② 有向图：方向不对称，反向必须不可达
//   ③ 孤立点：不可达 = INF，对角线 = 0
//   ④ 路径还原：Path 矩阵能把 0→2 追回 0→1→2
//   ⑤ AE 19 点：与 19 次 Dijkstra 交叉验证，361 个格子全等
//
#ifndef C_LEARNING_TESTFLOYD_H
#define C_LEARNING_TESTFLOYD_H

void FloydSmallGraphTest(void);
void FloydDirectedAsymmetryTest(void);
void FloydUnreachableTest(void);
void FloydPathReconstructTest(void);
void FloydMatchesDijkstraTest(void);

#endif //C_LEARNING_TESTFLOYD_H
