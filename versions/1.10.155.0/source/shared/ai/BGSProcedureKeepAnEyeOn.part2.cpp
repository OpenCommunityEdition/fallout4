#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x1406e80c0
// BSTDerivedCreator<BGSProcedureKeepAnEyeOn,IProcedure>::Create   bstcreatefactory.h:110
namespace f4m_1406e80d0 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray_1406e80d0
{
    UnkArray_1406e80d0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406e80d0
{
    UnkList_1406e80d0() { unk18 = false; }

    UnkArray_1406e80d0 unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList_1406e80d0 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureKeepAnEyeOn : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureKeepAnEyeOn();
};

BGSProcedureBase* BSTDerivedCreator_Create()
{
    return new BGSProcedureKeepAnEyeOn();
}
}   // namespace f4m_1406e80d0
