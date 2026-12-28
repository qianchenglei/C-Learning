//
// Created by 14266 on 2026/12/18.
//
#include "Find.h"
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include <stdlib.h>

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
    switch(DataKind) {
        case 0: {
            TargetData->DataLength = 0;
            for(int i=0;i<Count;i++) {
                TargetData->Data[i] = Values[i];
                TargetData->DataLength++;
            }
            TargetData->DataKind = 0;
            QuickSort(TargetData->Data, 0, TargetData->DataLength - 1);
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
            assert(0);   /* 传了 -1 或者 2 这种非法 DataKind */
        }
    }
}

void SequentialSearch(const RawDataUnit *Table, const RawDataType SearchKey) {
    switch(Table->DataKind) {
        case 0: {
            bool Found = false;
            for(int i=0;i<Table->DataLength;i++) {
                if(Comparer(Table->Data[i], SearchKey) == COMPARE_EQUAL) {
                    printf("The prime key found at index %d\n",i);
                    Found = true;
                    break;
                }
            }
            if(!Found) {
                printf("The prime key not found at index");
                break;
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
