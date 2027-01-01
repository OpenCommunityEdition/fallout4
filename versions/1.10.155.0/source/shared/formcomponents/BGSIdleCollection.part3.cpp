// @f4 0x14013fec0
// BGSIdleCollection::ClearDataComponent   bgsidlecollection.cpp:75
#include "f4_common.h"

class BGSIdleCollection;
class MemoryManager;
class BGSIdleCollection {
public:
    virtual void ClearDataComponent();
};
class MemoryManager {
    friend class ::BGSIdleCollection;
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x14013fed0
void BGSIdleCollection::ClearDataComponent()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v2;
    bool v4;

    v4 = DAT_1438cce00 != 2;
    MemoryContextScope ctx0(0x62);
    v2 = *(uint8_t **)(self + 0x10);
    if (v4) {
        ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    ((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v2), false);
    self[9] = (uint8_t)0x0;
    *(uint64_t *)(self + 0x10) = 0;
    return;
}
