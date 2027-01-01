#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140010cf0
// BGSProcedureBase::~BGSProcedureBase   bgsprocedure.h:140
namespace f4m_140010cf0 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);
void MemoryManager_Deallocate(char* buffer, void* ptr, bool aligned);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

inline void FreeMemory(void* ptr)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, false);
}

struct BGSPackageFlagOverrides;

class IProcedure
{
public:
    virtual ~IProcedure() {}
};

class BGSProcedureBase : public IProcedure
{
public:
    struct ParameterArray
    {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
        uint64_t extra;

        ~ParameterArray()
        {
            if (allocator.data != 0)
            {
                allocator.Deallocate();
                base.size = 0;
            }
            BSTArrayBase_dtor(&base);
            BSTArrayHeapAllocator_dtor(&allocator);
        }
    };

    ParameterArray Parameters;
    uint32_t uiFlags;
    BGSPackageFlagOverrides* pFlagOverrides;

    virtual ~BGSProcedureBase();
};

// src: PC_PDB_2019 0x140010cf0
BGSProcedureBase::~BGSProcedureBase()
{
    FreeMemory(pFlagOverrides);
}
}   // namespace f4m_140010cf0
