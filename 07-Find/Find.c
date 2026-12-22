//
// Created by 14266 on 2026/12/18.
//
#include "Find.h"

void InitRawData(const RawDataType *Values, int Count,RawDataUnit *TargetData,int DataKind) {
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
            if(TargetData->DataLength > 1&&TargetData->DataLength == Count) {
                return;
            }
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
            break;
        }
    }
}

void SequentialSearch(const RawDataUnit *Table, RawDataType SearchKey) {
    switch(Table->DataKind) {
        case 0: {
            bool Found = false;
            for(int i=0;i<Table->DataLength;i++) {
                if(Table->Data[i] == SearchKey) {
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
            ChainDataNode *Cursor = Table->ChainHead->Next;
            for(int i=0;i<Table->DataLength;i++) {
                if(Cursor->Data == SearchKey) {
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
