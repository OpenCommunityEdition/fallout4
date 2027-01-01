#include "f4_common.h"
#include "NiObject.h"
#include <new>

// @f4 0x141c2b600
// BSBlendTreadTransfInterpolator::CreateObject   bsblendtreadtransfinterpolator.cpp:40
namespace f4m_141c2b610 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
// src: RTTI
class NiBlendInterpolator : public NiObject {
protected:
    // NiBlendInterpolator::NiBlendInterpolator  // src: PC_PDB_2019 0x141c2aaa0
    NiBlendInterpolator();
    uint8_t pad010[0x38];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSBlendTreadTransfInterpolator : public NiBlendInterpolator {
public:
    BSBlendTreadTransfInterpolator() : field048(0.0f) {}
    static NiObject* CreateObject();

    float field048;  // src: reasoned (+0x48)
    uint32_t unk04c;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c2b610
NiObject* BSBlendTreadTransfInterpolator::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(BSBlendTreadTransfInterpolator), 0, false);
    if (memory) {
        return new (memory) BSBlendTreadTransfInterpolator;
    }
    return 0;
}
}   // namespace f4m_141c2b610
