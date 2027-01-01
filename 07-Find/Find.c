//
// Created by 14266 on 2026/12/18.
//
#include "Find.h"
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

static void BuildIndexTable(RawDataUnit *Table);

static int HashFunction(RawDataType Key, int TableSize) {
    if (TableSize <= 0) {return -1;}
    const int Hash = Key % TableSize;
    return Hash < 0 ? Hash + TableSize : Hash;
}
// 更换元素类型时，在这里定义排序和查找共用的比较规则。
static CompareResult Comparer(const RawDataType Left, const RawDataType Right) {
    if (Left == Right) {
        return COMPARE_EQUAL;
    }
    if (Left < Right) {
        return COMPARE_LESS;
    }
    if (Left > Right) {
        return COMPARE_GREATER;
    }
    return COMPARE_INVALID;
}

static void QuickSort(RawDataType *Data, const int Lower_Bound, const int Upper_Bound) {
    if (Lower_Bound >= Upper_Bound) {
        return;
    }
    int Left = Lower_Bound;
    int Right = Upper_Bound;
    const RawDataType Pivot = Data[Lower_Bound + (Upper_Bound - Lower_Bound) / 2];
    while (Left <= Right) {
        while (Comparer(Data[Left], Pivot) == COMPARE_LESS) {
            Left++;
        }
        while (Comparer(Data[Right], Pivot) == COMPARE_GREATER) {
            Right--;
        }
        if (Left <= Right) {
            const RawDataType Temp = Data[Left];
            Data[Left] = Data[Right];
            Data[Right] = Temp;
            Left++;
            Right--;
        }
    }
    QuickSort(Data, Lower_Bound, Right);
    QuickSort(Data, Left, Upper_Bound);
}
static bool BinarySearchRecursive(const RawDataUnit *Table, const RawDataType SearchKey, int Lower_Bound, int Upper_Bound, int *Result)
{
    if (Lower_Bound > Upper_Bound) {return false;}
    int Mid_P = Lower_Bound + (Upper_Bound - Lower_Bound) / 2;
    switch(Comparer(SearchKey, Table->Data[Mid_P])) {
        case COMPARE_EQUAL: {
            *Result = Mid_P;
            return true;
        }
        case COMPARE_GREATER: {
            Lower_Bound=Mid_P+1;
            return BinarySearchRecursive(Table,SearchKey,Lower_Bound,Upper_Bound,Result);

        }
        case COMPARE_LESS: {
            Upper_Bound=Mid_P-1;
            return BinarySearchRecursive(Table,SearchKey,Lower_Bound,Upper_Bound,Result);
        }
        default: {
            return false;
        }
    }
}
void InitRawData(const RawDataType *Values, const int Count, RawDataUnit *TargetData, const int DataKind) {
    assert(TargetData != NULL);
    assert(Count >= 0 && Count <= MaxFindRawDataUnit);
    assert(!(Values == NULL && Count > 0));
    TargetData->BlockSize = 0;
    TargetData->BlockCount = 0;
    switch(DataKind) {
        case 2:
        case 0: {
            TargetData->DataLength = 0;
            for(int i=0;i<Count;i++) {
                TargetData->Data[i] = Values[i];
                TargetData->DataLength++;
            }
            TargetData->DataKind = DataKind;
            if (DataKind == 0) {
                QuickSort(TargetData->Data, 0, TargetData->DataLength - 1);
            }
            BuildIndexTable(TargetData);
            break;
        }
        case 1: {
            TargetData->ChainHead = malloc(sizeof(ChainDataNode));
            assert(TargetData->ChainHead != NULL);
            TargetData->ChainHead->Next = NULL;

            ChainDataNode *tailNode = TargetData->ChainHead;   /* 尾指针：从头结点出发 */
            for (int i = 0; i < Count; i++) {
                ChainDataNode *newNode = malloc(sizeof(ChainDataNode));
                assert(newNode != NULL);
                newNode->Data = Values[i];
                newNode->Next = NULL;
                tailNode->Next = newNode;
                tailNode = newNode;
            }
            TargetData->DataLength = Count;
            TargetData->DataKind = 1;
            break;
        }
        default: {
            assert(0);   /* 非法 DataKind */
        }
    }
}

// 返回相对于 Data 的下标，未找到时返回 -1。
static int SequentialSearchTool(const RawDataType *Data, const int Length, const RawDataType SearchKey) {
    for (int i = 0; i < Length; i++) {
        if (Comparer(Data[i], SearchKey) == COMPARE_EQUAL) {
            return i;
        }
    }
    return -1;
}

void SequentialSearch(const RawDataUnit *Table, const RawDataType SearchKey) {
    switch(Table->DataKind) {
        case 2:
        case 0: {
            const int Index = SequentialSearchTool(Table->Data, Table->DataLength, SearchKey);
            if (Index >= 0) {
                printf("The prime key found at index %d\n", Index);
            } else {
                printf("The prime key not found\n");
            }
            break;
        }
        case 1: {
            bool Found = false;
            const ChainDataNode *Cursor = Table->ChainHead->Next;
            for(int i=0;i<Table->DataLength;i++) {
                if(Comparer(Cursor->Data, SearchKey) == COMPARE_EQUAL) {
                    printf("The prime key found at index %d\n",i);
                    Found = true;
                    break;
                }
                Cursor = Cursor->Next;
            }
            if(!Found) {
                printf("The prime key not found at index");
                break;
            }
            break;
        }
        default: {
            assert(0);
        }
    }
}

void Binary_Search(const RawDataUnit *Table, const RawDataType SearchKey) {
    switch (Table->DataKind)
    {
        case 0: {
            const int Lower_Bound = 0;
            const int Upper_Bound = Table->DataLength - 1;
            int ResultIndex = 0;
            if (BinarySearchRecursive(Table,SearchKey,Lower_Bound,Upper_Bound,&ResultIndex)) {
                printf("The prime key found at index %d\n",ResultIndex);
                return;
            }else {
                printf("The prime key not found");
            }
            break;
        }
        default:
            break;
    }
}

void BlockSearch(const RawDataUnit *Table, RawDataType SearchKey) {
    if (Table == NULL) {
        return;
    }
    switch (Table->DataKind) {
        case 2:
        case 0: {
            for (int i=0;i<Table->BlockCount;i++) {
                const IndexUnit *Block = &Table->IndexTable[i];
                const CompareResult Order = Comparer(SearchKey, Table->Data[Block->MaxKeyIndex]);
                if (Order == COMPARE_EQUAL) {
                    printf("The data found in block %d at index %d\n", i + 1, Block->MaxKeyIndex);
                    return;
                }
                if (Order == COMPARE_LESS) {
                    const int Length = Block->EndIndex - Block->StartIndex + 1;
                    const int Offset = SequentialSearchTool(Table->Data + Block->StartIndex, Length, SearchKey);
                    if (Offset >= 0) {
                        printf("The data found in block %d at index %d\n", i + 1, Block->StartIndex + Offset);
                        return;
                    }
                    break;
                }
            }
            printf("The data not found\n");
            break;
        }
        default:
            break;
    }
}

void HashSearch(const RawDataUnit *Table, RawDataType SearchKey) {
    if (Table == NULL || Table->DataLength <= 0) {
        return;
    }
    switch (Table->DataKind) {
        case 0: {
            const int TableSize = Table->DataLength;
            ChainDataNode *HashCache[TableSize];
            for (int i = 0; i < TableSize; i++) {
                HashCache[i] = NULL;
            }

            // 每个元素对应一个节点，整批申请，统一释放。
            ChainDataNode *Nodes = malloc(TableSize * sizeof *Nodes);
            if (Nodes == NULL) {
                printf("Hash table could not be created\n");
                return;
            }
            for (int i = 0; i < Table->DataLength; i++) {
                const int Index = HashFunction(Table->Data[i], TableSize);
                Nodes[i].Data = Table->Data[i];
                Nodes[i].Next = HashCache[Index];
                HashCache[Index] = &Nodes[i];
            }

            const int SearchKeyHash = HashFunction(SearchKey, TableSize);
            ChainDataNode *Cursor = HashCache[SearchKeyHash];
            int Pos = 0;
            while (Cursor && Comparer(Cursor->Data, SearchKey) != COMPARE_EQUAL) {
                Cursor = Cursor->Next;
                Pos++;
            }
            if (Cursor) {
                printf("The hash found at index %d Position %d\n",
                       SearchKeyHash, Pos);
            } else {
                printf("The hash not found\n");
            }
            free(Nodes);
            break;
        }
    }
}

// ================= 分块建表辅助代码（可独立重写） =================
// 入口为 BuildIndexTable。只重排 Table->Data，不改传入的原数组。
// 块间有序，块内不要求有序。相同关键字可以跨块。

static void SwapData(RawDataType *Left, RawDataType *Right) {
    const RawDataType Temp = *Left;
    *Left = *Right;
    *Right = Temp;
}

// 三路快速选择：只继续处理目标下标所在的一侧。
static void QuickSelect(RawDataType *Data, int Left, int Right, const int Target) {
    while (Left < Right) {
        const RawDataType Pivot = Data[Left + (Right - Left) / 2];
        int Less = Left, Greater = Right, i = Left;
        while (i <= Greater) {
            const CompareResult Order = Comparer(Data[i], Pivot);
            if (Order == COMPARE_LESS) {
                SwapData(&Data[Less++], &Data[i++]);
            } else if (Order == COMPARE_GREATER) {
                SwapData(&Data[i], &Data[Greater--]);
            } else {
                assert(Order == COMPARE_EQUAL);
                i++;
            }
        }
        if (Target < Less) {
            Right = Less - 1;
        } else if (Target > Greater) {
            Left = Greater + 1;
        } else {
            return;
        }
    }
}

// 先划出中间的块边界，两侧分别处理，递归到单块就停止。
static void DivideBlocks(RawDataUnit *Table, const int First, const int Last) {
    if (First >= Last) {
        return;
    }
    const int Middle = First + (Last - First) / 2;
    const IndexUnit *Index = Table->IndexTable;
    QuickSelect(Table->Data, Index[First].StartIndex, Index[Last].EndIndex,
                Index[Middle].EndIndex);
    DivideBlocks(Table, First, Middle);
    DivideBlocks(Table, Middle + 1, Last);
}

static void BuildIndexTable(RawDataUnit *Table) {
    if (Table->DataLength == 0) {
        return;
    }
    Table->BlockSize = (int)ceil(sqrt(Table->DataLength));
    Table->BlockCount = (int)ceil((double)Table->DataLength / Table->BlockSize);
    for (int i = 0; i < Table->BlockCount; i++) {
        IndexUnit *Block = &Table->IndexTable[i];
        Block->StartIndex = i * Table->BlockSize;
        Block->EndIndex = Block->StartIndex + Table->BlockSize - 1;
        if (Block->EndIndex >= Table->DataLength) {
            Block->EndIndex = Table->DataLength - 1;
        }
    }
    if (Table->DataKind == 2) {
        DivideBlocks(Table, 0, Table->BlockCount - 1);
    }
    for (int i = 0; i < Table->BlockCount; i++) {
        IndexUnit *Block = &Table->IndexTable[i];
        Block->MaxKeyIndex = Block->EndIndex;
        if (Table->DataKind == 2) {
            for (int j = Block->StartIndex; j < Block->EndIndex; j++) {
                if (Comparer(Table->Data[j], Table->Data[Block->MaxKeyIndex]) == COMPARE_GREATER) {
                    Block->MaxKeyIndex = j;
                }
            }
        }
    }
}
