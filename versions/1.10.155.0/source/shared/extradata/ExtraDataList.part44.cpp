// @f4 0x1400916b0
// ExtraDataList::AddRoomLinkedPortalRef   extradatalist.cpp:10494
#include "f4_common.h"

class BSExtraData;
class ExtraDataList;
class MemoryManager;
void ExtraDataList_AddRoomLinkedPortalRef(uint8_t *self,int *a2);
class ExtraDataList {
public:
    ::BSExtraData * GetExtraData(unsigned char) const;
};
class MemoryManager {
    friend void ::ExtraDataList_AddRoomLinkedPortalRef(uint8_t *self,int *a2);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern int BSUntypedPointerHandle_hNull;
extern __declspec(thread) uint32_t etMemContextS;

uint64_t GetOrCreateRoomRefData();

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void ExtraDataList_AddRoomLinkedPortalRef(uint8_t *self,int *a2)
{
    int v2;
    int *v3;
    uint8_t *v4;
    int *v5;

    v2 = BSUntypedPointerHandle_hNull;
    MemoryContextScope ctx0(0x5e);
    if (*a2 != v2) {
        v3 = (int *)GetOrCreateRoomRefData();
    }
    else {
        v4 = ((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData('w')));
        if (v4 == (uint8_t *)0x0) goto LAB_140091794;
        v3 = *(int **)(v4 + 0x18);
    }
    if (v3 != (int *)0x0) {
        v2 = *a2;
        v5 = v3;
        do {
            if (*v5 == v2) goto LAB_140091794;
            v5 = *(int **)(v5 + 2);
        } while (v5 != (int *)0x0);
        if (v2 != 0) {
            if (*v3 != 0) {
                if (DAT_1438cce00 != 2) {
                    ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                }
                v5 = (int *)(((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x10, 0, false))));
                if (v5 != (int *)0x0) {
                    *v5 = *v3;
                    v5[2] = 0;
                    v5[3] = 0;
                }
                else {
                    v5 = (int *)0x0;
                }
                *(uint64_t *)(v5 + 2) = *(uint64_t *)(v3 + 2);
                *(int **)(v3 + 2) = v5;
                *v3 = *a2;
            }
            else {
                *v3 = v2;
            }
        }
    }
LAB_140091794:
    ;
    return;
}
