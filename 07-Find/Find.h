//
// Created by 14266 on 2026/12/18.
//

#ifndef C_LEARNING_FIND_H
#define C_LEARNING_FIND_H
#define MaxFindRawDataUnit 100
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
typedef struct FindData {
    RawDataType Data[MaxFindRawDataUnit];
    ChainDataNode *ChainHead;
    int DataLength;
    int DataKind;//-1未定义 1 链式 0 数组
}RawDataUnit;
void InitRawData(const RawDataType *Values,int Count,RawDataUnit *TargetData,int DataKind);
void SequentialSearch(const RawDataUnit *Table,RawDataType SearchKey);
void Binary_Search(const RawDataUnit *Table,RawDataType SearchKey);
#endif //C_LEARNING_FIND_H
