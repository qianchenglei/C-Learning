//
// Created by 14266 on 2026/12/18.
//

#ifndef C_LEARNING_FIND_H
#define C_LEARNING_FIND_H
#define MaxBlockCount 10
#define MaxFindRawDataUnit (MaxBlockCount * MaxBlockCount)
typedef enum {
    COMPARE_INVALID = -2,
    COMPARE_LESS    = -1,
    COMPARE_EQUAL   =  0,
    COMPARE_GREATER =  1
} CompareResult;
typedef  int RawDataType;
typedef struct ChainDataNode {
    RawDataType Data;
    struct ChainDataNode *Next;
}ChainDataNode;
// 分块索引，两个下标都包含在块内。
typedef struct {
    int StartIndex;
    int EndIndex;
    int MaxKeyIndex; // 块内最大元素在 Data 中的下标
} IndexUnit;

typedef struct FindData {
    RawDataType Data[MaxFindRawDataUnit];
    ChainDataNode *ChainHead;
    int DataLength;
    int DataKind;//-1未定义 1 链式 0 全局升序数组 2 块间有序数组
    int BlockSize;
    int BlockCount;
    IndexUnit IndexTable[MaxBlockCount];
}RawDataUnit;
// 修改数组内容后重新初始化，以同步索引。二分查找只适用于 0。
void InitRawData(const RawDataType *Values,int Count,RawDataUnit *TargetData,int DataKind);
void SequentialSearch(const RawDataUnit *Table,RawDataType SearchKey);
void Binary_Search(const RawDataUnit *Table,RawDataType SearchKey);
void BlockSearch(const RawDataUnit *Table,RawDataType SearchKey);
void HashSearch(const RawDataUnit *Table,RawDataType SearchKey);
#endif //C_LEARNING_FIND_H
