// @f4 0x1400beda0
// ExtraFollowerSwimBreadcrumbs::RemoveFirstCrumb   extradataobjects.cpp:3531
#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class ExtraFollowerSwimBreadcrumbs;
class MemoryManager;
class ExtraFollowerSwimBreadcrumbs {
public:
    void RemoveFirstCrumb();
};
class MemoryManager {
    friend class ::ExtraFollowerSwimBreadcrumbs;
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t etMemContextS;
void BSSimpleList_RemoveAll(uint8_t *, vfunc_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1400beda0
void ExtraFollowerSwimBreadcrumbs::RemoveFirstCrumb()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v2;
    uint8_t *this_00;

    MemoryContextScope ctx0(0x5e);
    v2 = *(uint8_t **)(self + 0x30);
    if (v2 != (uint8_t *)0x0) {
        if (DAT_1438cce00 != 2) {
            ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        ((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v2), false);
    }
    this_00 = *(uint8_t **)(self + 0x38);
    if (this_00 != (uint8_t *)0x0) {
        *(uint64_t *)(self + 0x38) = *(uint64_t *)(this_00 + 8);
        *(uint64_t *)(self + 0x30) = *(uint64_t *)this_00;
        *(uint64_t *)(this_00 + 8) = 0;
        BSSimpleList_RemoveAll(this_00,(vfunc_t *)0x0,(uint8_t *)0x0);
        if (DAT_1438cce00 != 2) {
            ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        ((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_00), false);
    }
    else {
        *(uint64_t *)(self + 0x30) = 0;
    }
    return;
}
