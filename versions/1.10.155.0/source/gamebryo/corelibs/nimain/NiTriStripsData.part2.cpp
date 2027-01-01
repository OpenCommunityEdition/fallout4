#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141bd6e90
// NiTriStripsData::~NiTriStripsData   nitristripsdata.cpp:149
namespace f4m_141bd6ea0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void NiFree(void* p);

struct SharedBlock_141bd6ea0
{
    char pad00[0x18];
    int refCount;                   // 0x18
};

class NiTriStripsData;
SharedBlock_141bd6ea0* NiObject_GetGroup(NiTriStripsData* data) throw();
void NiObjectGroup_dtor(SharedBlock_141bd6ea0* block) throw();

class NiGeometryData_FUN_141bdb0e0
{
public:
    virtual ~NiGeometryData_FUN_141bdb0e0();

    char pad08[0x88 - 8];
    void* field88;                  // 0x88
    void* field90;                  // 0x90
};

// src: RTTI (class name)
class NiTriStripsData : public NiGeometryData_FUN_141bdb0e0
{
public:
    virtual ~NiTriStripsData();
};

static inline void ReleaseBlock(SharedBlock_141bd6ea0* block)
{
    if (--block->refCount == 0)
    {
        NiObjectGroup_dtor(block);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
    }
}

NiTriStripsData::~NiTriStripsData()
{
    if (NiObject_GetGroup(this))
    {
        ReleaseBlock(NiObject_GetGroup(this));
        ReleaseBlock(NiObject_GetGroup(this));
    }
    else
    {
        NiFree(field88);
        NiFree(field90);
    }
}
}   // namespace f4m_141bd6ea0
