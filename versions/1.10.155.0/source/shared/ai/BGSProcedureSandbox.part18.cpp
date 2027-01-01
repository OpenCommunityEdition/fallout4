#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>
#include "BSPathingLocation.h"
#include <new>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x1406fcef0
// BSTDerivedCreator<BGSProcedureSandbox,IProcedure>::Create   bstcreatefactory.h:110
namespace f4m_1406fcf00 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray_1406fcf00
{
    UnkArray_1406fcf00()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406fcf00
{
    UnkList_1406fcf00() { unk18 = false; }

    UnkArray_1406fcf00 unk00;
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

    UnkList_1406fcf00 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureSandbox : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureSandbox();
};

BGSProcedureBase* BSTDerivedCreator_Create()
{
    return new BGSProcedureSandbox();
}
}   // namespace f4m_1406fcf00
